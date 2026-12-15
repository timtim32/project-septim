// Minimal JSON for the control channel: a parser for requests and a writer for replies. Only what vibctl sends and
// reads: objects, arrays, strings (with \uXXXX below 0x80 and the usual escapes), numbers, booleans and null.
#ifndef DEVTOOLS_JSON_H
#define DEVTOOLS_JSON_H

#include <map>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>

namespace devtools
{
struct JsonValue
{
    enum Kind
    {
        NUL,
        BOOL,
        NUMBER,
        STRING,
        ARRAY,
        OBJECT
    } eKind = NUL;
    bool bValue = false;
    double fValue = 0.0;
    std::string kString;
    std::vector<JsonValue> kArray;
    std::map<std::string, JsonValue> kObject;

    const JsonValue* Get(const char* apKey) const
    {
        if (eKind != OBJECT)
            return nullptr;
        auto it = kObject.find(apKey);
        return it == kObject.end() ? nullptr : &it->second;
    }
    // A string, or a number or boolean in its text form ("" otherwise).
    std::string Text() const
    {
        if (eKind == STRING)
            return kString;
        if (eKind == BOOL)
            return bValue ? "1" : "0";
        if (eKind == NUMBER)
        {
            char ac[40];
            snprintf(ac, sizeof(ac), "%.17g", fValue);
            return ac;
        }
        return std::string();
    }
};

// Parses apText into arOut; false (and arError) on malformed input.
inline bool JsonParse(const std::string& akText, JsonValue& arOut, std::string& arError)
{
    struct P
    {
        const std::string& s;
        size_t i;
        std::string& err;
        void Ws()
        {
            while (i < s.size() && (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' || s[i] == '\n'))
                i++;
        }
        bool Fail(const char* m)
        {
            if (err.empty())
                err = std::string(m) + " at " + std::to_string(i);
            return false;
        }
        bool Str(std::string& o)
        {
            if (i >= s.size() || s[i] != '"')
                return Fail("expected string");
            i++;
            while (i < s.size() && s[i] != '"')
            {
                char c = s[i++];
                if (c != '\\')
                {
                    o += c;
                    continue;
                }
                if (i >= s.size())
                    return Fail("bad escape");
                char e = s[i++];
                switch (e)
                {
                    case 'n': o += '\n'; break;
                    case 't': o += '\t'; break;
                    case 'r': o += '\r'; break;
                    case 'b': o += '\b'; break;
                    case 'f': o += '\f'; break;
                    case 'u':
                    {
                        if (i + 4 > s.size())
                            return Fail("bad \\u");
                        unsigned v = (unsigned)strtoul(s.substr(i, 4).c_str(), nullptr, 16);
                        i += 4;
                        if (v < 0x80)
                            o += (char)v;
                        else if (v < 0x800)
                        {
                            o += (char)(0xC0 | (v >> 6));
                            o += (char)(0x80 | (v & 0x3F));
                        }
                        else
                        {
                            o += (char)(0xE0 | (v >> 12));
                            o += (char)(0x80 | ((v >> 6) & 0x3F));
                            o += (char)(0x80 | (v & 0x3F));
                        }
                        break;
                    }
                    default: o += e; break;
                }
            }
            if (i >= s.size())
                return Fail("unterminated string");
            i++;
            return true;
        }
        bool Val(JsonValue& v, int depth)
        {
            if (depth > 32)
                return Fail("too deep");
            Ws();
            if (i >= s.size())
                return Fail("unexpected end");
            char c = s[i];
            if (c == '{')
            {
                v.eKind = JsonValue::OBJECT;
                i++;
                Ws();
                if (i < s.size() && s[i] == '}')
                {
                    i++;
                    return true;
                }
                for (;;)
                {
                    Ws();
                    std::string k;
                    if (!Str(k))
                        return false;
                    Ws();
                    if (i >= s.size() || s[i] != ':')
                        return Fail("expected ':'");
                    i++;
                    if (!Val(v.kObject[k], depth + 1))
                        return false;
                    Ws();
                    if (i < s.size() && s[i] == ',')
                    {
                        i++;
                        continue;
                    }
                    if (i < s.size() && s[i] == '}')
                    {
                        i++;
                        return true;
                    }
                    return Fail("expected ',' or '}'");
                }
            }
            if (c == '[')
            {
                v.eKind = JsonValue::ARRAY;
                i++;
                Ws();
                if (i < s.size() && s[i] == ']')
                {
                    i++;
                    return true;
                }
                for (;;)
                {
                    v.kArray.emplace_back();
                    if (!Val(v.kArray.back(), depth + 1))
                        return false;
                    Ws();
                    if (i < s.size() && s[i] == ',')
                    {
                        i++;
                        continue;
                    }
                    if (i < s.size() && s[i] == ']')
                    {
                        i++;
                        return true;
                    }
                    return Fail("expected ',' or ']'");
                }
            }
            if (c == '"')
            {
                v.eKind = JsonValue::STRING;
                return Str(v.kString);
            }
            if (!s.compare(i, 4, "true"))
            {
                v.eKind = JsonValue::BOOL;
                v.bValue = true;
                i += 4;
                return true;
            }
            if (!s.compare(i, 5, "false"))
            {
                v.eKind = JsonValue::BOOL;
                i += 5;
                return true;
            }
            if (!s.compare(i, 4, "null"))
            {
                i += 4;
                return true;
            }
            char* pEnd = nullptr;
            double f = strtod(s.c_str() + i, &pEnd);
            if (pEnd == s.c_str() + i)
                return Fail("unexpected character");
            v.eKind = JsonValue::NUMBER;
            v.fValue = f;
            i = pEnd - s.c_str();
            return true;
        }
    } p{akText, 0, arError};
    arOut = JsonValue();
    if (!p.Val(arOut, 0))
        return false;
    p.Ws();
    if (p.i != akText.size())
        return p.Fail("trailing characters");
    return true;
}

// Builds a JSON text: Begin/End objects and arrays, Key before each member, then a value.
class JsonWriter
{
public:
    std::string kOut;

    JsonWriter& BeginObject()
    {
        Sep();
        kOut += '{';
        m_kFirst.push_back(true);
        return *this;
    }
    JsonWriter& EndObject()
    {
        kOut += '}';
        m_kFirst.pop_back();
        return *this;
    }
    JsonWriter& BeginArray()
    {
        Sep();
        kOut += '[';
        m_kFirst.push_back(true);
        return *this;
    }
    JsonWriter& EndArray()
    {
        kOut += ']';
        m_kFirst.pop_back();
        return *this;
    }
    JsonWriter& Key(const char* apKey)
    {
        Sep();
        Quote(apKey);
        kOut += ':';
        m_bAfterKey = true;
        return *this;
    }
    JsonWriter& String(const std::string& akValue)
    {
        Sep();
        Quote(akValue);
        return *this;
    }
    JsonWriter& Number(double afValue)
    {
        Sep();
        char ac[40];
        if (afValue != afValue || afValue > 1e300 || afValue < -1e300)
            snprintf(ac, sizeof(ac), "null");
        else if (afValue == (double)(long long)afValue && afValue < 9e15 && afValue > -9e15)
            snprintf(ac, sizeof(ac), "%lld", (long long)afValue);
        else
            snprintf(ac, sizeof(ac), "%.9g", afValue);  // a float round-trips: coordinates replay exactly
        kOut += ac;
        return *this;
    }
    JsonWriter& Bool(bool abValue)
    {
        Sep();
        kOut += abValue ? "true" : "false";
        return *this;
    }
    JsonWriter& Null()
    {
        Sep();
        kOut += "null";
        return *this;
    }
    // A JSON text written elsewhere, as one value.
    JsonWriter& Raw(const std::string& akJson)
    {
        Sep();
        kOut += akJson;
        return *this;
    }

    JsonWriter& Member(const char* k, const std::string& v) { return Key(k).String(v); }
    JsonWriter& Member(const char* k, const char* v) { return Key(k).String(v ? v : ""); }
    JsonWriter& Member(const char* k, double v) { return Key(k).Number(v); }
    JsonWriter& Member(const char* k, int v) { return Key(k).Number(v); }
    JsonWriter& Member(const char* k, unsigned long long v) { return Key(k).Number((double)v); }
    JsonWriter& MemberBool(const char* k, bool v) { return Key(k).Bool(v); }

private:
    std::vector<bool> m_kFirst;
    bool m_bAfterKey = false;

    void Sep()
    {
        if (m_bAfterKey)
        {
            m_bAfterKey = false;
            return;
        }
        if (!m_kFirst.empty())
        {
            if (!m_kFirst.back())
                kOut += ',';
            m_kFirst.back() = false;
        }
    }
    void Quote(const std::string& s)
    {
        kOut += '"';
        for (unsigned char c : s)
        {
            if (c == '"' || c == '\\')
            {
                kOut += '\\';
                kOut += (char)c;
            }
            else if (c == '\n')
                kOut += "\\n";
            else if (c == '\r')
                kOut += "\\r";
            else if (c == '\t')
                kOut += "\\t";
            else if (c < 0x20)
            {
                char ac[8];
                snprintf(ac, sizeof(ac), "\\u%04x", c);
                kOut += ac;
            }
            else
                kOut += (char)c;
        }
        kOut += '"';
    }
};
}  // namespace devtools

#endif
