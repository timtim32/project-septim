// BAIN packages (openspec: mod-setup, "BAIN packages", "BAIN wizard"), written from the Wrye Bash Technical Readme:
// numbered sub-packages ("00 Core", "10 Option"), ini tweaks, and the wizard.txt language. Run as a pure function of
// the answers: the first question without one stops the run (Setup.h).
#include "Launcher/Setup.h"
#include "Launcher/Unpack.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <sstream>

namespace launcher
{
namespace
{
std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

std::string Top(const std::string& p)
{
    size_t i = p.find('/');
    return i == std::string::npos ? "" : p.substr(0, i);
}

bool Numbered(const std::string& d)
{
    size_t i = 0;
    while (i < d.size() && isdigit((unsigned char)d[i]))
        i++;
    return i > 0 && i < d.size() && (d[i] == ' ' || d[i] == '_' || d[i] == '-');
}

std::string Under(const std::string& akRoot) { return akRoot.empty() ? "" : akRoot + "/"; }

bool IsPlugin(const std::string& p)
{
    std::string l = Lower(p);
    return l.size() > 4 && (l.compare(l.size() - 4, 4, ".esp") == 0 || l.compare(l.size() - 4, 4, ".esm") == 0);
}

// The package's numbered sub-packages, in name order.
std::vector<std::string> SubPackages(const Source& s)
{
    auto Less = [](const std::string& a, const std::string& b) { return Lower(a) < Lower(b); };
    std::set<std::string, decltype(Less)> k(Less);   // in name order, case ignored
    std::string kPre = Under(s.kRoot);
    for (const std::string& f : s.kFiles)
    {
        if (f.compare(0, kPre.size(), kPre) != 0)
            continue;
        std::string t = Top(f.substr(kPre.size()));
        if (Numbered(t))
            k.insert(t);
    }
    return std::vector<std::string>(k.begin(), k.end());
}

std::string ReadText(const std::string& p)
{
    std::ifstream f(p, std::ios::binary);
    std::stringstream k;
    k << f.rdbuf();
    return k.str();
}

// An ini tweak's lines as ops on Oblivion.ini.
void TweakOps(const std::string& akText, std::vector<IniOp>& akOut)
{
    std::istringstream f(akText);
    std::string kSection;
    for (std::string l; std::getline(f, l);)
    {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' '))
            l.pop_back();
        size_t c = l.find(';');
        if (c != std::string::npos)
            l = l.substr(0, c);
        if (l.empty())
            continue;
        if (l[0] == '[' && l.find(']') != std::string::npos)
        {
            kSection = l.substr(1, l.find(']') - 1);
            continue;
        }
        size_t e = l.find('=');
        if (e == std::string::npos || kSection.empty())
            continue;
        std::string k = l.substr(0, e), v = l.substr(e + 1);
        while (!k.empty() && k.back() == ' ')
            k.pop_back();
        while (!v.empty() && v[0] == ' ')
            v.erase(0, 1);
        while (!v.empty() && (v.back() == ' ' || v.back() == '\t'))
            v.pop_back();
        akOut.push_back({"Oblivion.ini", kSection, k, v});
    }
}

// Files of the chosen sub-packages (later ones win), plugins filtered and renamed; with no sub-packages the package
// root's own data is the package.
void PackageFiles(const Source& s, const std::vector<std::string>& akSubs, const std::set<std::string>* apPlugins,
                  const std::map<std::string, std::string>& akRenames, Plan& akPlan)
{
    std::string kPre = Under(s.kRoot);
    std::vector<std::string> kAll = SubPackages(s);
    std::vector<std::string> kUse;
    for (const std::string& x : kAll)
        if (std::find(akSubs.begin(), akSubs.end(), x) != akSubs.end())
            kUse.push_back(x);
    auto Add = [&](const std::string& f, const std::string& kData) {
        if (kData.empty())
            return;
        std::string kName = kData;
        if (IsPlugin(kData) && kData.find('/') == std::string::npos)
        {
            if (apPlugins && !apPlugins->count(Lower(kData)))
                return;
            auto r = akRenames.find(Lower(kData));
            if (r != akRenames.end())
                kName = r->second;
        }
        akPlan.kFiles.push_back({f, kName});
    };
    if (kAll.empty())
    {
        std::vector<std::string> kRel;
        for (const std::string& f : s.kFiles)
            if (f.compare(0, kPre.size(), kPre) == 0)
                kRel.push_back(f.substr(kPre.size()));
        std::string kData = DataRootOf(kRel);
        std::string kDataPre = Under(kData);
        for (const std::string& r : kRel)
            if (Lower(r).compare(0, kDataPre.size(), Lower(kDataPre)) == 0 && Lower(r) != "wizard.txt")
                Add(kPre + r, r.substr(kDataPre.size()));
        return;
    }
    for (const std::string& sub : kUse)
    {
        std::string p = kPre + sub + "/";
        for (const std::string& f : s.kFiles)
            if (f.compare(0, p.size(), p) == 0)
                Add(f, f.substr(p.size()));
    }
}

// ---- the wizard.txt language ----
struct Value
{
    enum Kind
    {
        INT,
        FLOAT,
        STR,
        LIST
    } e = INT;
    long long i = 0;
    double f = 0;
    std::string s;
    std::vector<Value> l;
    static Value Int(long long v)
    {
        Value x;
        x.i = v;
        return x;
    }
    static Value Num(double v)
    {
        Value x;
        x.e = FLOAT;
        x.f = v;
        return x;
    }
    static Value Str(const std::string& v)
    {
        Value x;
        x.e = STR;
        x.s = v;
        return x;
    }
    double D() const { return e == FLOAT ? f : e == INT ? (double)i : ScriptNumber(s); }
    bool True() const { return e == STR ? !s.empty() : e == LIST ? !l.empty() : D() != 0; }
    std::string S() const
    {
        if (e == STR)
            return s;
        if (e == FLOAT)
        {
            char ac[64];
            snprintf(ac, sizeof(ac), "%g", f);
            return ac;
        }
        return std::to_string(i);
    }
};

struct Tok
{
    enum Kind
    {
        END,
        NUM,
        STR,
        ID,
        OP
    } e = END;
    std::string s;
};

std::vector<Tok> Lex(const std::string& l, std::string* apError)
{
    std::vector<Tok> k;
    size_t i = 0;
    while (i < l.size())
    {
        char c = l[i];
        if (c == ' ' || c == '\t')
        {
            i++;
            continue;
        }
        if (c == ';')
            break;
        Tok t;
        if (c == '"' || c == '\'')
        {
            t.e = Tok::STR;
            for (i++; i < l.size() && l[i] != c; i++)
            {
                if (l[i] == '\\' && i + 1 < l.size())
                {
                    char n = l[++i];
                    t.s += n == 'n' ? '\n' : n == 't' ? '\t' : n;
                }
                else
                    t.s += l[i];
            }
            i++;
        }
        else if (isdigit((unsigned char)c) || (c == '.' && i + 1 < l.size() && isdigit((unsigned char)l[i + 1])))
        {
            t.e = Tok::NUM;
            while (i < l.size() && (isdigit((unsigned char)l[i]) || l[i] == '.'))
                t.s += l[i++];
        }
        else if (isalpha((unsigned char)c) || c == '_')
        {
            t.e = Tok::ID;
            while (i < l.size() && (isalnum((unsigned char)l[i]) || l[i] == '_'))
                t.s += l[i++];
        }
        else
        {
            t.e = Tok::OP;
            static const char* const kap[] = {
                "==:", "!=:", "+=", "-=", "*=", "/=", "^=", "%=", "==", "!=", "<=", ">=", "in:", "**"};
            for (const char* p : kap)
                if (l.compare(i, strlen(p), p) == 0)
                {
                    t.s = p;
                    break;
                }
            if (t.s.empty())
                t.s = std::string(1, c);
            i += t.s.size();
        }
        k.push_back(t);
    }
    if (apError)
        apError->clear();
    return k;
}

class Wizard
{
public:
    Wizard(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv)
        : m_kSource(akSource), m_kAnswers(akAnswers), m_kEnv(akEnv)
    {
        m_kSubs = SubPackages(akSource);
        // Every plugin of every sub-package starts selected; no sub-package does.
        for (const std::string& f : akSource.kFiles)
        {
            std::string n = f.substr(f.rfind('/') == std::string::npos ? 0 : f.rfind('/') + 1);
            if (IsPlugin(n))
                m_kPlugins.insert(Lower(n));
        }
    }

    SetupResult Run(const std::string& akScript)
    {
        std::istringstream f(akScript);
        bool bJoin = false;
        for (std::string l; std::getline(f, l);)
        {
            while (!l.empty() && (l.back() == '\r' || l.back() == ' ' || l.back() == '\t'))
                l.pop_back();
            // a line ending in '\' continues on the next (the joined lines count as one)
            if (bJoin)
                m_kLines.back() += l;
            else
                m_kLines.push_back(l);
            bJoin = !m_kLines.back().empty() && m_kLines.back().back() == '\\';
            if (bJoin)
                m_kLines.back().pop_back();
        }
        for (const std::string& l : m_kLines)
            m_kToks.push_back(Lex(l, nullptr));
        Signal e = Exec(0, m_kLines.size());
        SetupResult r;
        if (e == SIG_QUESTION)
        {
            r.bQuestion = true;
            r.kQuestion = m_kQuestion;
            return r;
        }
        if (e == SIG_ERROR)
        {
            r.kError = m_kError;
            return r;
        }
        std::vector<std::string> kSel(m_kSelected.begin(), m_kSelected.end());
        PackageFiles(m_kSource, kSel, &m_kPlugins, m_kRenames, r.kPlan);
        r.kPlan.kIni = m_kIni;
        r.kPlan.kNotApplied = m_kNotApplied;
        r.kPlan.kNotes = m_kNotes;
        return r;
    }

private:
    enum Signal
    {
        SIG_NONE,
        SIG_BREAK,
        SIG_CONTINUE,
        SIG_RETURN,
        SIG_QUESTION,
        SIG_ERROR
    };
    const Source& m_kSource;
    const std::vector<std::string>& m_kAnswers;
    const SetupEnv& m_kEnv;
    size_t m_uiAnswer = 0;
    std::vector<std::string> m_kLines;
    std::vector<std::vector<Tok>> m_kToks;
    std::vector<std::string> m_kSubs;
    std::set<std::string> m_kSelected;   // sub-package names
    std::set<std::string> m_kPlugins;    // lower-case plugin names that stay selected
    std::map<std::string, std::string> m_kRenames;
    std::map<std::string, Value> m_kVars;
    std::vector<IniOp> m_kIni;
    std::vector<std::string> m_kNotApplied, m_kNotes;
    Question m_kQuestion;
    std::string m_kError;
    int m_iSteps = 0;

    std::string Key(size_t i) const { return m_kToks[i].empty() || m_kToks[i][0].e != Tok::ID ? "" : m_kToks[i][0].s; }

    // ---- expressions: a precedence climber over one line's tokens ----
    struct Ctx
    {
        const std::vector<Tok>* t;
        size_t i;
        bool bOk = true;
    };
    const Tok& Peek(Ctx& c) const
    {
        static Tok s_kEnd;
        return c.i < c.t->size() ? (*c.t)[c.i] : s_kEnd;
    }
    bool Is(Ctx& c, const char* op) const
    {
        const Tok& t = Peek(c);
        return (t.e == Tok::OP || t.e == Tok::ID) && t.s == op;
    }
    Value Fail(Ctx& c, const std::string& k)
    {
        if (c.bOk)
            m_kError = k;
        c.bOk = false;
        return Value();
    }

    Value Or(Ctx& c)
    {
        Value v = And(c);
        while (c.bOk && (Is(c, "or") || Is(c, "|")))
        {
            c.i++;
            Value w = And(c);
            v = Value::Int(v.True() || w.True());
        }
        return v;
    }
    Value And(Ctx& c)
    {
        Value v = Not(c);
        while (c.bOk && (Is(c, "and") || Is(c, "&")))
        {
            c.i++;
            Value w = Not(c);
            v = Value::Int(v.True() && w.True());
        }
        return v;
    }
    Value Not(Ctx& c)
    {
        if (Is(c, "not") || Is(c, "!"))
        {
            c.i++;
            return Value::Int(!Not(c).True());
        }
        return Cmp(c);
    }
    Value Cmp(Ctx& c)
    {
        Value v = Add(c);
        while (c.bOk)
        {
            const Tok& t = Peek(c);
            std::string o = t.s;
            if (!((t.e == Tok::OP && (o == "==" || o == "!=" || o == "<" || o == ">" || o == "<=" || o == ">=" ||
                                      o == "==:" || o == "!=:" || o == "in:")) ||
                  (t.e == Tok::ID && o == "in")))
                break;
            c.i++;
            Value w = Add(c);
            if (o == "in" || o == "in:")
            {
                bool b = false;
                if (w.e == Value::LIST)
                    for (const Value& x : w.l)
                        b = b || (o == "in:" ? Lower(x.S()) == Lower(v.S()) : x.S() == v.S());
                else
                    b = (o == "in:" ? Lower(w.S()).find(Lower(v.S())) : w.S().find(v.S())) != std::string::npos;
                v = Value::Int(b);
                continue;
            }
            bool bStr = v.e == Value::STR || w.e == Value::STR;
            int r;
            if (bStr)
            {
                std::string a = v.S(), b = w.S();
                if (o == "==:" || o == "!=:")
                {
                    a = Lower(a);
                    b = Lower(b);
                }
                r = a < b ? -1 : a > b ? 1 : 0;
            }
            else
                r = v.D() < w.D() ? -1 : v.D() > w.D() ? 1 : 0;
            bool b = (o == "==" || o == "==:")   ? r == 0
                     : (o == "!=" || o == "!=:") ? r != 0
                     : o == "<"                  ? r < 0
                     : o == ">"                  ? r > 0
                     : o == "<="                 ? r <= 0
                                                 : r >= 0;
            v = Value::Int(b);
        }
        return v;
    }
    static Value Arith(const Value& v, const Value& w, char o)
    {
        if (o == '+' && (v.e == Value::STR || w.e == Value::STR))
            return Value::Str(v.S() + w.S());
        if (v.e == Value::INT && w.e == Value::INT && o != '/' && o != '^')
        {
            long long a = v.i, b = w.i;
            return Value::Int(o == '+' ? a + b : o == '-' ? a - b : o == '*' ? a * b : (b ? a % b : 0));
        }
        double a = v.D(), b = w.D();
        double r = o == '+'   ? a + b
                   : o == '-' ? a - b
                   : o == '*' ? a * b
                   : o == '/' ? (b != 0 ? a / b : 0)
                   : o == '%' ? (b != 0 ? std::fmod(a, b) : 0)
                              : std::pow(a, b);
        if (o == '/' && v.e == Value::INT && w.e == Value::INT && b != 0 && std::fmod(a, b) == 0)
            return Value::Int((long long)r);
        return Value::Num(r);
    }
    Value Add(Ctx& c)
    {
        Value v = Mul(c);
        while (c.bOk && (Is(c, "+") || Is(c, "-")))
        {
            char o = Peek(c).s[0];
            c.i++;
            v = Arith(v, Mul(c), o);
        }
        return v;
    }
    Value Mul(Ctx& c)
    {
        Value v = Pow(c);
        while (c.bOk && (Is(c, "*") || Is(c, "/") || Is(c, "%")))
        {
            char o = Peek(c).s[0];
            c.i++;
            v = Arith(v, Pow(c), o);
        }
        return v;
    }
    Value Pow(Ctx& c)
    {
        Value v = Unary(c);
        if (c.bOk && (Is(c, "^") || Is(c, "**")))
        {
            c.i++;
            v = Arith(v, Pow(c), '^');
        }
        return v;
    }
    Value Unary(Ctx& c)
    {
        if (Is(c, "-"))
        {
            c.i++;
            return Arith(Value::Int(0), Unary(c), '-');
        }
        if (Is(c, "+"))
            c.i++;
        return Postfix(c);
    }
    std::vector<Value> CallArgs(Ctx& c)
    {
        std::vector<Value> k;
        c.i++;   // (
        while (c.bOk && !Is(c, ")") && Peek(c).e != Tok::END)
        {
            k.push_back(Or(c));
            if (Is(c, ","))
                c.i++;
        }
        if (Is(c, ")"))
            c.i++;
        else
            Fail(c, "a call without ')'");
        return k;
    }
    Value Postfix(Ctx& c)
    {
        Value v = Primary(c);
        while (c.bOk)
        {
            if (Is(c, "["))
            {
                c.i++;
                std::string s = v.S();
                long long n = (long long)s.size();
                long long a = 0, b = n;
                bool bSlice = false;
                if (!Is(c, ":"))
                    a = (long long)Or(c).D();
                if (Is(c, ":"))
                {
                    bSlice = true;
                    c.i++;
                    if (!Is(c, "]"))
                        b = (long long)Or(c).D();
                }
                if (Is(c, "]"))
                    c.i++;
                if (a < 0)
                    a += n;
                if (b < 0)
                    b += n;
                a = std::max(0LL, std::min(a, n));
                b = std::max(a, std::min(b, n));
                v = bSlice ? Value::Str(s.substr((size_t)a, (size_t)(b - a)))
                           : Value::Str(a < n ? s.substr((size_t)a, 1) : "");
            }
            else if (Is(c, ".") && c.i + 1 < c.t->size() && (*c.t)[c.i + 1].e == Tok::ID)
            {
                std::string m = Lower((*c.t)[c.i + 1].s);
                c.i += 2;
                std::vector<Value> a;
                if (Is(c, "("))
                    a = CallArgs(c);
                a.insert(a.begin(), v);
                v = Call(c, m, a);
            }
            else
                break;
        }
        return v;
    }
    Value Primary(Ctx& c)
    {
        const Tok t = Peek(c);
        if (t.e == Tok::NUM)
        {
            c.i++;
            return t.s.find('.') != std::string::npos ? Value::Num(ScriptNumber(t.s))
                                                      : Value::Int(std::strtoll(t.s.c_str(), nullptr, 10));
        }
        if (t.e == Tok::STR)
        {
            c.i++;
            return Value::Str(t.s);
        }
        if (Is(c, "("))
        {
            c.i++;
            Value v = Or(c);
            if (Is(c, ")"))
                c.i++;
            return v;
        }
        if (t.e == Tok::ID)
        {
            c.i++;
            if (t.s == "True")
                return Value::Int(1);
            if (t.s == "False")
                return Value::Int(0);
            if (t.s == "SubPackages")
            {
                Value v;
                v.e = Value::LIST;
                for (const std::string& s : m_kSubs)
                    v.l.push_back(Value::Str(s));
                return v;
            }
            if (Is(c, "("))
            {
                std::vector<Value> a = CallArgs(c);
                return Call(c, Lower(t.s), a);
            }
            auto it = m_kVars.find(t.s);
            if (it == m_kVars.end())
                return Fail(c, "unknown variable " + t.s);
            return it->second;
        }
        return Fail(c, "unexpected '" + t.s + "'");
    }

    int PluginStatus(const std::string& n) const
    {
        if (m_kEnv.fPluginActive && m_kEnv.fPluginActive(n))
            return 2;
        if (m_kEnv.fDataFileExists && m_kEnv.fDataFileExists(n))
            return 0;
        return -1;
    }

    Value Call(Ctx& c, const std::string& f, const std::vector<Value>& a)
    {
        auto S = [&](size_t i) { return i < a.size() ? a[i].S() : std::string(); };
        if (f == "compareobversion")
        {
            std::string x = m_kEnv.kGameVersion, y = S(0);
            std::istringstream p(x), q(y);
            for (int i = 0; i < 4; i++)
            {
                long u = 0, w = 0;
                char ch;
                p >> u;
                q >> w;
                if (u != w)
                    return Value::Int(u < w ? -1 : 1);
                p >> ch;
                q >> ch;
            }
            return Value::Int(0);
        }
        if (f == "compareseversion" || f == "comparewbversion")
            return Value::Int(1);   // the port's own command set stands in for the newest OBSE
        if (f == "comparegeversion")
            return Value::Int(-1);
        if (f == "datafileexists")
        {
            bool b = !a.empty();
            for (const Value& v : a)
                b = b && m_kEnv.fDataFileExists && m_kEnv.fDataFileExists(v.S());
            return Value::Int(b);
        }
        if (f == "getpluginstatus" || f == "getespmstatus")
            return Value::Int(PluginStatus(S(0)));
        if (f == "len")
            return Value::Int(a.empty()               ? 0
                              : a[0].e == Value::LIST ? (long long)a[0].l.size()
                                                      : (long long)S(0).size());
        if (f == "str")
            return Value::Str(S(0));
        if (f == "int")
            return Value::Int(a.empty() ? 0 : (long long)a[0].D());
        if (f == "float")
            return Value::Num(a.empty() ? 0 : a[0].D());
        if (f == "lower")
            return Value::Str(Lower(S(0)));
        if (f == "find" || f == "rfind")
        {
            std::string s = S(0), x = S(1);
            size_t r = f == "find" ? s.find(x, a.size() > 2 ? (size_t)a[2].D() : 0) : s.rfind(x);
            return Value::Int(r == std::string::npos ? -1 : (long long)r);
        }
        if (f == "startswith" || f == "endswith")
        {
            std::string s = S(0), x = S(1);
            bool b = s.size() >= x.size() && (f == "startswith" ? s.compare(0, x.size(), x) == 0
                                                                : s.compare(s.size() - x.size(), x.size(), x) == 0);
            return Value::Int(b);
        }
        if (f == "getfilename" || f == "getfolder")
        {
            std::string s = S(0);
            std::replace(s.begin(), s.end(), '/', '\\');
            size_t i = s.rfind('\\');
            if (f == "getfilename")
                return Value::Str(i == std::string::npos ? s : s.substr(i + 1));
            return Value::Str(i == std::string::npos ? "" : s.substr(0, i));
        }
        return Fail(c, "unknown function " + f);
    }

    bool Eval(size_t aiLine, size_t aiStart, Value* apOut)
    {
        Ctx c{&m_kToks[aiLine], aiStart};
        *apOut = Or(c);
        if (c.bOk && c.i < c.t->size())
        {
            m_kError = "line " + std::to_string(aiLine + 1) + ": unexpected '" + (*c.t)[c.i].s + "'";
            return false;
        }
        if (!c.bOk)
            m_kError = "line " + std::to_string(aiLine + 1) + ": " + m_kError;
        return c.bOk;
    }

    // The arguments of a command: expressions separated by commas.
    bool Args(size_t aiLine, std::vector<Value>* apOut)
    {
        Ctx c{&m_kToks[aiLine], 1};
        while (c.bOk && c.i < c.t->size())
        {
            apOut->push_back(Or(c));
            if (Is(c, ","))
                c.i++;
            else if (c.i < c.t->size())
                Fail(c, "expected ','");
        }
        if (!c.bOk)
            m_kError = "line " + std::to_string(aiLine + 1) + ": " + m_kError;
        return c.bOk;
    }

    // ---- blocks ----
    static bool Opens(const std::string& k)
    {
        return k == "If" || k == "While" || k == "For" || k == "SelectOne" || k == "SelectMany";
    }
    static bool Closes(const std::string& k)
    {
        return k == "EndIf" || k == "EndWhile" || k == "EndFor" || k == "EndSelect";
    }
    // The line closing the block opened at aiOpen, and the lines of its middle keywords at depth 0.
    size_t Close(size_t aiOpen, size_t aiEnd, const std::set<std::string>& akMid, std::vector<size_t>* apMid) const
    {
        int iDepth = 0;
        for (size_t i = aiOpen + 1; i < aiEnd; i++)
        {
            std::string k = Key(i);
            if (Opens(k))
                iDepth++;
            else if (Closes(k))
            {
                if (iDepth == 0)
                    return i;
                iDepth--;
            }
            else if (iDepth == 0 && akMid.count(k) && apMid)
                apMid->push_back(i);
        }
        return aiEnd;
    }

    bool Ask(const Question& q, std::vector<std::string>* apOut)
    {
        if (m_uiAnswer < m_kAnswers.size())
        {
            *apOut = SplitAnswer(m_kAnswers[m_uiAnswer++]);
            return true;
        }
        m_kQuestion = q;
        return false;
    }

    Signal Error(size_t i, const std::string& k)
    {
        m_kError = "line " + std::to_string(i + 1) + ": " + k;
        return SIG_ERROR;
    }

    Signal Exec(size_t aiFrom, size_t aiTo)
    {
        for (size_t i = aiFrom; i < aiTo; i++)
        {
            if (++m_iSteps > 200000)
                return Error(i, "the wizard runs too long (a loop that never ends?)");
            const std::vector<Tok>& t = m_kToks[i];
            if (t.empty())
                continue;
            std::string k = Key(i);
            if (k == "If")
            {
                std::vector<size_t> kMid;
                size_t uiEnd = Close(i, aiTo, {"Elif", "Else"}, &kMid);
                std::vector<size_t> kHeads = {i};
                kHeads.insert(kHeads.end(), kMid.begin(), kMid.end());
                for (size_t h = 0; h < kHeads.size(); h++)
                {
                    size_t uiHead = kHeads[h], uiNext = h + 1 < kHeads.size() ? kHeads[h + 1] : uiEnd;
                    bool b = true;
                    if (Key(uiHead) != "Else")
                    {
                        Value v;
                        if (!Eval(uiHead, 1, &v))
                            return SIG_ERROR;
                        b = v.True();
                    }
                    if (b)
                    {
                        Signal s = Exec(uiHead + 1, uiNext);
                        if (s != SIG_NONE)
                            return s;
                        break;
                    }
                }
                i = uiEnd;
            }
            else if (k == "While")
            {
                size_t uiEnd = Close(i, aiTo, {}, nullptr);
                while (true)
                {
                    Value v;
                    if (!Eval(i, 1, &v))
                        return SIG_ERROR;
                    if (!v.True())
                        break;
                    Signal s = Exec(i + 1, uiEnd);
                    if (s == SIG_BREAK)
                        break;
                    if (s != SIG_NONE && s != SIG_CONTINUE)
                        return s;
                    if (++m_iSteps > 200000)
                        return Error(i, "the wizard runs too long (a loop that never ends?)");
                }
                i = uiEnd;
            }
            else if (k == "For")
            {
                size_t uiEnd = Close(i, aiTo, {}, nullptr);
                Signal s = For(i, uiEnd);
                if (s != SIG_NONE)
                    return s;
                i = uiEnd;
            }
            else if (k == "SelectOne" || k == "SelectMany")
            {
                std::vector<size_t> kMid;
                size_t uiEnd = Close(i, aiTo, {"Case", "Default"}, &kMid);
                std::vector<Value> a;
                if (!Args(i, &a))
                    return SIG_ERROR;
                Question q;
                q.bMany = k == "SelectMany";
                q.kTitle = a.empty() ? "" : a[0].S();
                for (size_t j = 1; j + 2 < a.size() + 1 && j < a.size(); j += 3)
                {
                    Choice ch;
                    ch.kLabel = a[j].S();
                    if (!ch.kLabel.empty() && ch.kLabel[0] == '|')
                    {
                        ch.bDefault = true;
                        ch.kLabel.erase(0, 1);
                    }
                    ch.kDescription = j + 1 < a.size() ? a[j + 1].S() : "";
                    q.kChoices.push_back(ch);
                }
                if (!q.bMany && !q.kChoices.empty() &&
                    std::none_of(q.kChoices.begin(), q.kChoices.end(), [](const Choice& x) { return x.bDefault; }))
                    q.kChoices[0].bDefault = true;
                std::vector<std::string> kPicked;
                if (!Ask(q, &kPicked))
                    return SIG_QUESTION;
                bool bAny = false;
                for (int iPass = 0; iPass < 2; iPass++)
                    for (size_t h = 0; h < kMid.size(); h++)
                    {
                        size_t uiHead = kMid[h], uiNext = h + 1 < kMid.size() ? kMid[h + 1] : uiEnd;
                        bool bDefault = Key(uiHead) == "Default";
                        if (bDefault != (iPass == 1) || (bDefault && bAny))
                            continue;
                        if (!bDefault)
                        {
                            Value v;
                            if (!Eval(uiHead, 1, &v))
                                return SIG_ERROR;
                            if (std::find(kPicked.begin(), kPicked.end(), v.S()) == kPicked.end())
                                continue;
                        }
                        bAny = true;
                        Signal s = Exec(uiHead + 1, uiNext);
                        if (s != SIG_NONE && s != SIG_BREAK)
                            return s;
                    }
                i = uiEnd;
            }
            else if (k == "Break")
                return SIG_BREAK;
            else if (k == "Continue")
                return SIG_CONTINUE;
            else if (k == "Return")
                return SIG_RETURN;
            else if (k == "Case" || k == "Default" || k == "Elif" || k == "Else" || Closes(k))
                continue;
            else
            {
                Signal s = Statement(i, k);
                if (s != SIG_NONE)
                    return s;
            }
        }
        return SIG_NONE;
    }

    Signal For(size_t aiLine, size_t aiEnd)
    {
        const std::vector<Tok>& t = m_kToks[aiLine];
        if (t.size() < 4 || t[1].e != Tok::ID)
            return Error(aiLine, "For needs a variable");
        std::string kVar = t[1].s;
        std::vector<Value> kValues;
        if (t[2].s == "in")
        {
            Value v;
            if (!Eval(aiLine, 3, &v))
                return SIG_ERROR;
            if (v.e == Value::LIST)
                kValues = v.l;
            else
                for (char ch : v.S())
                    kValues.push_back(Value::Str(std::string(1, ch)));
        }
        else if (t[2].s == "from")
        {
            // For i from A to B [by C]: split the tokens at "to" and "by"
            size_t uiTo = 0, uiBy = 0;
            for (size_t j = 3; j < t.size(); j++)
                if (t[j].e == Tok::ID && t[j].s == "to")
                    uiTo = j;
                else if (t[j].e == Tok::ID && t[j].s == "by")
                    uiBy = j;
            if (!uiTo)
                return Error(aiLine, "For ... from without to");
            auto Part = [&](size_t a, size_t b, Value* v) {
                std::vector<Tok> k(t.begin() + (long)a, t.begin() + (long)b);
                Ctx c{&k, 0};
                *v = Or(c);
                return c.bOk;
            };
            Value a, b, s = Value::Int(1);
            if (!Part(3, uiTo, &a) || !Part(uiTo + 1, uiBy ? uiBy : t.size(), &b) ||
                (uiBy && !Part(uiBy + 1, t.size(), &s)))
                return Error(aiLine, m_kError);
            double fStep = s.D() == 0 ? 1 : s.D(), fFrom = a.D(), fTo = b.D();
            for (long long n = 0; n <= 100000; n++)
            {
                double v = fFrom + (double)n * fStep;
                if (fStep > 0 ? v > fTo : v < fTo)
                    break;
                kValues.push_back(a.e == Value::INT && s.e == Value::INT ? Value::Int((long long)v) : Value::Num(v));
            }
        }
        else
            return Error(aiLine, "For needs from or in");
        for (const Value& v : kValues)
        {
            m_kVars[kVar] = v;
            Signal s = Exec(aiLine + 1, aiEnd);
            if (s == SIG_BREAK)
                break;
            if (s != SIG_NONE && s != SIG_CONTINUE)
                return s;
        }
        return SIG_NONE;
    }

    Signal Statement(size_t i, const std::string& k)
    {
        const std::vector<Tok>& t = m_kToks[i];
        // assignment: name = expr, name += expr ...
        if (t.size() >= 2 && t[0].e == Tok::ID && t[1].e == Tok::OP &&
            (t[1].s == "=" || t[1].s == "+=" || t[1].s == "-=" || t[1].s == "*=" || t[1].s == "/=" || t[1].s == "^=" ||
             t[1].s == "%="))
        {
            Value v;
            if (!Eval(i, 2, &v))
                return SIG_ERROR;
            if (t[1].s != "=")
            {
                auto it = m_kVars.find(t[0].s);
                if (it == m_kVars.end())
                    return Error(i, "unknown variable " + t[0].s);
                v = Arith(it->second, v, t[1].s[0]);
            }
            m_kVars[t[0].s] = v;
            return SIG_NONE;
        }
        std::vector<Value> a;
        if (!Args(i, &a))
            return SIG_ERROR;
        auto S = [&](size_t j) { return j < a.size() ? a[j].S() : std::string(); };
        auto Sub = [&](const std::string& n) -> std::string {
            for (const std::string& s : m_kSubs)
                if (Lower(s) == Lower(n))
                    return s;
            return "";
        };
        if (k == "SelectSubPackage" || k == "DeSelectSubPackage")
        {
            std::string s = Sub(S(0));
            if (s.empty())
                return Error(i, "no sub-package " + S(0));
            if (k == "SelectSubPackage")
                m_kSelected.insert(s);
            else
                m_kSelected.erase(s);
        }
        else if (k == "SelectAll")
        {
            m_kSelected.insert(m_kSubs.begin(), m_kSubs.end());
            for (const std::string& f : m_kSource.kFiles)
                if (IsPlugin(f))
                    m_kPlugins.insert(Lower(f.substr(f.rfind('/') == std::string::npos ? 0 : f.rfind('/') + 1)));
        }
        else if (k == "DeSelectAll")
        {
            m_kSelected.clear();
            m_kPlugins.clear();
        }
        else if (k == "SelectEspm" || k == "SelectPlugin")
            m_kPlugins.insert(Lower(S(0)));
        else if (k == "DeSelectEspm" || k == "DeSelectPlugin")
            m_kPlugins.erase(Lower(S(0)));
        else if (k == "SelectAllEspms" || k == "SelectAllPlugins")
        {
            for (const std::string& f : m_kSource.kFiles)
                if (IsPlugin(f))
                    m_kPlugins.insert(Lower(f.substr(f.rfind('/') == std::string::npos ? 0 : f.rfind('/') + 1)));
        }
        else if (k == "DeSelectAllEspms" || k == "DeSelectAllPlugins")
            m_kPlugins.clear();
        else if (k == "RenameEspm" || k == "RenamePlugin")
            m_kRenames[Lower(S(0))] = S(1);
        else if (k == "ResetEspmName" || k == "ResetPluginName")
            m_kRenames.erase(Lower(S(0)));
        else if (k == "ResetAllEspmNames" || k == "ResetAllPluginNames")
            m_kRenames.clear();
        else if (k == "Note")
            m_kNotes.push_back(S(0));
        else if (k == "Cancel")
        {
            m_kError = "The mod's setup stopped" + (a.empty() ? std::string(".") : ": " + S(0));
            return SIG_ERROR;
        }
        else if (k == "RequireVersions")
        {
            Ctx c{&t, 0};
            if (!S(0).empty() && Call(c, "compareobversion", {a[0]}).i < 0)
            {
                m_kError = "The mod needs Oblivion " + S(0) + " or newer.";
                return SIG_ERROR;
            }
        }
        else if (k == "EditINI" || k == "DisableINILine")
        {
            std::string kFile = S(0), kLow = Lower(kFile);
            if (kLow == "oblivion.ini" || kLow == "oblivion")
            {
                if (k == "EditINI")
                    m_kIni.push_back({"Oblivion.ini", S(1), S(2), S(3)});
                else
                    m_kNotApplied.push_back("DisableINILine " + S(1) + " " + S(2) + " in Oblivion.ini (not supported)");
            }
            else
                m_kNotApplied.push_back(k + " " + kFile + " [" + S(1) + "] " + S(2) +
                                        " (only Oblivion.ini is supported)");
        }
        else
            return Error(i, "the setup uses " + k + ", which Project Septim does not support");
        return SIG_NONE;
    }
};
}  // namespace

bool LooksLikeBain(const std::vector<std::string>& akFiles, std::string* apRoot, bool* apWizard)
{
    // One top folder around everything (not a data folder itself) is unwrapped.
    std::string kRoot;
    std::set<std::string> kTops;
    bool bLoose = false;
    for (const std::string& f : akFiles)
    {
        std::string t = Top(f);
        if (t.empty())
            bLoose = true;
        else
            kTops.insert(t);
    }
    if (!bLoose && kTops.size() == 1 && !Numbered(*kTops.begin()) && Lower(*kTops.begin()) != "data")
        kRoot = *kTops.begin();
    std::string kPre = Under(kRoot);
    std::set<std::string> kSubs;
    bool bWizard = false;
    for (const std::string& f : akFiles)
    {
        if (f.compare(0, kPre.size(), kPre) != 0)
            continue;
        std::string r = f.substr(kPre.size());
        if (Lower(r) == "wizard.txt")
            bWizard = true;
        std::string t = Top(r);
        if (Numbered(t))
            kSubs.insert(t);
    }
    if (kSubs.size() < 2 && !bWizard)
        return false;
    *apRoot = kRoot;
    *apWizard = bWizard;
    return true;
}

SetupResult RunBain(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv&)
{
    SetupResult r;
    std::vector<std::string> kSubs = SubPackages(akSource);
    Question q;
    q.kTitle = "Choose the parts to install";
    q.bMany = true;
    for (const std::string& s : kSubs)
        q.kChoices.push_back({s, "", s.compare(0, 2, "00") == 0});
    if (akAnswers.empty())
    {
        r.bQuestion = true;
        r.kQuestion = std::move(q);
        return r;
    }
    // ini tweaks aimed at Oblivion.ini
    std::string kPre = Under(akSource.kRoot);
    std::vector<std::pair<std::string, std::string>> kTweaks;   // label, source path
    for (const std::string& f : akSource.kFiles)
    {
        if (f.compare(0, kPre.size(), kPre) != 0)
            continue;
        std::string rel = f.substr(kPre.size()), l = Lower(rel);
        if (l.compare(0, 11, "ini tweaks/") == 0 && l.size() > 4 && l.compare(l.size() - 4, 4, ".ini") == 0 &&
            l.compare(11, 8, "oblivion") == 0 && rel.find('/', 11) == std::string::npos)
            kTweaks.push_back({rel.substr(11, rel.size() - 15), f});
    }
    if (!kTweaks.empty() && akAnswers.size() < 2)
    {
        Question t;
        t.kTitle = "Ini tweaks";
        t.bMany = true;
        for (const auto& k : kTweaks)
            t.kChoices.push_back({k.first, "Settings for Oblivion.ini, applied only while the mod is on", false});
        r.bQuestion = true;
        r.kQuestion = std::move(t);
        return r;
    }
    PackageFiles(akSource, SplitAnswer(akAnswers[0]), nullptr, {}, r.kPlan);
    if (akAnswers.size() >= 2)
        for (const std::string& n : SplitAnswer(akAnswers[1]))
            for (const auto& k : kTweaks)
                if (k.first == n)
                    TweakOps(ReadText(akSource.kDir + "/" + k.second), r.kPlan.kIni);
    return r;
}

SetupResult RunBainWizard(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv)
{
    Wizard w(akSource, akAnswers, akEnv);
    return w.Run(akSource.kScript);
}
}  // namespace launcher
