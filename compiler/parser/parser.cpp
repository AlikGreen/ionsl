#include "parser.h"

#include <format>
#include <utility>

#include "../compiler.h"

namespace ionsl
{
    Parser::Parser(const std::span<Token> tokens, Compiler& compiler, std::string name, std::filesystem::path path)
        : m_tokens(tokens), m_module(compiler, std::move(name), std::move(path)), m_symbolTable(compiler.m_symbolTable), m_scopeTable(compiler.m_scopeTable), m_declAllocator(compiler.m_declAllocator)
    {
        m_currentScope = ScopeId::None;
        m_pendingAttributes = m_module.arena().create<Attributes>();
    }

    Module Parser::parse(const std::span<Token> tokens, Compiler& compiler, const std::string &name, const std::filesystem::path &path)
    {
        Parser parser{tokens, compiler, name, path};
        return parser.parse();
    }

    Module Parser::parse()
    {
        while(!atEnd())
        {
            m_module.declarations().push_back(parseDeclaration());
        }

        return std::move(m_module); // maybe should clone?
    }

    QualifiedName Parser::parseName()
    {
        QualifiedName qualified;
        do
        {
            auto name = std::string(consume(TokenKind::Identifier).text);
            qualified.parts.push_back(m_symbolTable.intern(name));
        }
        while(match(TokenKind::ColonColon));
        return qualified;
    }

    ConstantValue Parser::parseLiteral()
    {
        switch (advance().kind)
        {
            case TokenKind::NumberLiteral:
            {
                std::string_view text = previous().text;
                if(text.starts_with("0x") || text.starts_with("0X"))
                {
                    uint64_t value;
                    text.remove_prefix(2);
                    // TODO check error code:  auto [ptr, ec] =
                    std::from_chars(text.data(), text.data() + text.size(), value, 16);
                    return ConstantInt{value, IntKind::Unsigned};
                }
                if (text.contains('.') || text.contains('e') || text.contains('E'))
                {
                    FloatKind kind = FloatKind::Double;
                    if(text.ends_with("f"))
                    {
                        text.remove_suffix(1);
                        kind = FloatKind::Float;
                    }

                    double value;
                    std::from_chars(text.data(), text.data() + text.size(), value, std::chars_format::general);
                    // TODO handle error
                    return ConstantFloat{value, kind};
                }
                if(text.starts_with("-"))
                {
                    int64_t value;
                    text.remove_prefix(1);
                    std::from_chars(text.data(), text.data() + text.size(), value);
                    // TODO handle error
                    return ConstantInt{static_cast<uint64_t>(-value), IntKind::Signed};
                }

                if(text.ends_with("u"))
                    text.remove_suffix(1);

                uint64_t value;
                std::from_chars(text.data(), text.data() + text.size(), value, 10);
                // TODO handle error
                return ConstantInt{value, IntKind::Unsigned};
            }
            case TokenKind::StringLiteral:
                return std::string(previous().text.substr(1, previous().text.size()-2));
            case TokenKind::KwTrue:
                return true;
            case TokenKind::KwFalse:
                return false;
            default:
                return ConstantInt{0, IntKind::Unsigned};
        }
    }

    void Parser::parseAttributes()
    {
        SourceSpan startSpan = peek().span;
        while(match(TokenKind::LBracketLBracket))
        {
            auto* attr = create<Attribute>();
            attr->name = parseName();
            if(match(TokenKind::LParen))
            {
                bool first = true;
                do
                {
                    if (!first)
                        expect(TokenKind::Comma);

                    first = false;
                    attr->args.push_back(parseAttribArg());
                }
                while (!match(TokenKind::RParen));
            }
            expect(TokenKind::RBracketRBracket);
            attr->span = SourceSpan::between(startSpan, previous().span);
            m_pendingAttributes->attributes.push_back(attr);

            startSpan = peek().span;
        }
    }

    Attributes* Parser::takeAttributes()
    {
        auto* pending = m_pendingAttributes;
        m_pendingAttributes = create<Attributes>();
        return pending;
    }

    AttributeArg* Parser::parseAttribArg()
    {
        SourceSpan startSpan = peek().span;
        auto* arg = create<AttributeArg>();

        if(check(TokenKind::Identifier))
        {
            auto name = consume(TokenKind::Identifier);
            arg->name = m_symbolTable.intern(name.text);

            expect(TokenKind::Equal);
        }

        arg->expression = parseExpression();
        arg->span = SourceSpan::between(startSpan, previous().span);

        return arg;
    }

    void Parser::parseModifiers()
    {
        if (match(TokenKind::KwPrivate))
            m_pendingModifiers.access = AccessModifier::Private;
    }

    Modifiers Parser::takeModifiers()
    {
        Modifiers mods = m_pendingModifiers;
        m_pendingModifiers = Modifiers{};
        return mods;
    }

    ParserState Parser::saveState() const
    {
        return {
            m_pos,
            m_module.diagnostics().logs().size()
        };
    }

    void Parser::restoreState(const ParserState &state)
    {
        m_pos = state.m_tokenIndex;
        m_module.diagnostics().logs().resize(state.m_diagnosticCount);
    }

    bool Parser::atEnd() const
    {
        return m_pos >= m_tokens.size() || m_tokens[m_pos].kind == TokenKind::EndOfFile;
    }

    const Token& Parser::peek() const
    {
        return m_tokens[m_pos];
    }

    const Token & Parser::previous() const
    {
        return m_tokens[m_pos - 1];
    }

    const Token& Parser::advance()
    {
        m_pos++;
        return previous();
    }

    bool Parser::check(const TokenKind kind) const
    {
        return peek().kind == kind;
    }

    bool Parser::match(const TokenKind kind)
    {
        if(atEnd() || peek().kind != kind)
            return false;

        advance();
        return true;
    }

    bool Parser::expect(const TokenKind kind)
    {
        advance();

        if(previous().kind != kind)
            error(previous().span, "Expected {} found {}", tokenKindDisplayName(kind), tokenKindDisplayName(previous().kind));

        return previous().kind == kind;
    }

    const Token& Parser::consume(const TokenKind kind, std::string_view message)
    {
        advance();

        if(previous().kind != kind)
        {
            if (message.empty())
                error(peek().span, "Expected {} found {}", tokenKindDisplayName(kind), tokenKindDisplayName(previous().kind));
            else
                error(peek().span, "Expected {} found {}: {}", tokenKindDisplayName(kind), tokenKindDisplayName(previous().kind), message);
        }

        return previous();
    }
}
