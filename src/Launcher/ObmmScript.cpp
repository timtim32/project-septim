// The OBMM script language (openspec: mod-setup, "OMOD scripts"), written from the OBMM scripting reference: one
// command per line, arguments separated by spaces or in double quotes, %var% substituted, ';' comments. Recipes for
// C# OMODs (src/Launcher/Recipes) are written in it too, with one addition of ours: `If PluginActive "x.esp"`.
// Run as a pure function of the answers: the first question without one stops the run (Setup.h).
#include "Launcher/Setup.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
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

std::string Norm(std::string s)   // a data path as the script names it: lower case, '/', no leading or trailing '/'
{
    std::replace(s.begin(), s.end(), '\\', '/');
    s = Lower(s);
    while (!s.empty() && s[0] == '/')
        s.erase(0, 1);
    while (!s.empty() && s.back() == '/')
        s.pop_back();
    return s;
}

std::vector<std::string> Tokens(const std::string& l)
{
    std::vector<std::string> k;
    size_t i = 0;
    while (i < l.size())
    {
        while (i < l.size() && (l[i] == ' ' || l[i] == '\t'))
            i++;
        if (i >= l.size())
            break;
        if (l[i] == '"')
        {
            size_t j = l.find('"', i + 1);
            if (j == std::string::npos)
                j = l.size();
            k.push_back(l.substr(i + 1, j - i - 1));
            i = j + 1;
        }
        else
        {
            size_t j = i;
            while (j < l.size() && l[j] != ' ' && l[j] != '\t')
                j++;
            k.push_back(l.substr(i, j - i));
            i = j;
        }
    }
    return k;
}

int CompareVersions(const std::string& a, const std::string& b)
{
    std::istringstream x(a), y(b);
    for (int i = 0; i < 4; i++)
    {
        long p = 0, q = 0;
        char c;
        x >> p;
        y >> q;
        if (p != q)
            return p < q ? -1 : 1;
        x >> c;
        y >> c;
    }
    return 0;
}

// iSet/fSet expressions: numbers, + - * / % ^ and parentheses.
struct Expr
{
    const std::string& s;
    size_t i = 0;
    bool bOk = true;
    explicit Expr(const std::string& k) : s(k) {}
    void Skip()
    {
        while (i < s.size() && s[i] == ' ')
            i++;
    }
    double Atom()
    {
        Skip();
        if (i < s.size() && s[i] == '(')
        {
            i++;
            double v = Sum();
            Skip();
            if (i < s.size() && s[i] == ')')
                i++;
            return v;
        }
        if (i < s.size() && s[i] == '-')
        {
            i++;
            return -Atom();
        }
        char* e = nullptr;
        double v = strtod(s.c_str() + i, &e);
        if (e == s.c_str() + i)
            bOk = false;
        i = (size_t)(e - s.c_str());
        return v;
    }
    double Pow()
    {
        double v = Atom();
        Skip();
        if (i < s.size() && s[i] == '^')
        {
            i++;
            return std::pow(v, Pow());
        }
        return v;
    }
    double Prod()
    {
        double v = Pow();
        for (Skip(); i < s.size() && (s[i] == '*' || s[i] == '/' || s[i] == '%'); Skip())
        {
            char o = s[i++];
            double w = Pow();
            v = o == '*' ? v * w : o == '/' ? (w != 0 ? v / w : 0) : (w != 0 ? std::fmod(v, w) : 0);
        }
        return v;
    }
    double Sum()
    {
        double v = Prod();
        for (Skip(); i < s.size() && (s[i] == '+' || s[i] == '-'); Skip())
        {
            char o = s[i++];
            double w = Prod();
            v = o == '+' ? v + w : v - w;
        }
        return v;
    }
};

class Obmm
{
public:
    Obmm(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv)
        : m_kSource(akSource), m_kAnswers(akAnswers), m_kEnv(akEnv)
    {
        for (const std::string& p : akSource.kOmodPlugins)
            m_kPluginSet.insert(Norm(p));
        for (const std::string& f : akSource.kFiles)
        {
            m_kByNorm[Norm(f)] = f;
            if (!m_kPluginSet.count(Norm(f)))
                m_kData.insert(Norm(f));
        }
        m_kPlugins = m_kPluginSet;
    }

    SetupResult Run(const std::string& akScript)
    {
        std::istringstream f(akScript);
        for (std::string l; std::getline(f, l);)
        {
            while (!l.empty() && (l.back() == '\r' || l.back() == ' ' || l.back() == '\t'))
                l.pop_back();
            size_t i = 0;
            while (i < l.size() && (l[i] == ' ' || l[i] == '\t'))
                i++;
            l.erase(0, i);
            m_kLines.push_back(l);
        }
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
        for (const std::string& p : m_kData)
            r.kPlan.kFiles.push_back({m_kByNorm[p], m_kByNorm[p]});
        for (const std::string& p : m_kPlugins)
            if (m_kByNorm.count(p))
                r.kPlan.kFiles.push_back({m_kByNorm[p], m_kByNorm[p]});
        for (const auto& c : m_kCopies)
            r.kPlan.kFiles.push_back(c);
        r.kPlan.kIni = m_kIni;
        r.kPlan.kXml = m_kXml;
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
        SIG_EXIT,
        SIG_RETURN,
        SIG_QUESTION,
        SIG_ERROR
    };

    const Source& m_kSource;
    const std::vector<std::string>& m_kAnswers;
    const SetupEnv& m_kEnv;
    size_t m_uiAnswer = 0;
    std::vector<std::string> m_kLines;
    std::map<std::string, std::string> m_kVars;
    std::set<std::string> m_kData, m_kPlugins, m_kPluginSet;   // normalised paths
    std::map<std::string, std::string> m_kByNorm;              // normalised -> as in the source
    std::vector<std::pair<std::string, std::string>> m_kCopies;
    std::vector<IniOp> m_kIni;
    std::vector<XmlOp> m_kXml;
    std::vector<std::string> m_kNotApplied, m_kNotes;
    Question m_kQuestion;
    std::string m_kError;

    std::string Cmd(size_t i) const
    {
        std::vector<std::string> t = Tokens(m_kLines[i]);
        return t.empty() ? "" : Lower(t[0]);
    }
    bool IsComment(size_t i) const { return m_kLines[i].empty() || m_kLines[i][0] == ';'; }

    // %var% substituted into the line before it is split, so a variable can hold several quoted arguments.
    std::string Substituted(size_t i) const
    {
        std::string l = m_kLines[i];
        for (const auto& v : m_kVars)
        {
            std::string k = "%" + v.first + "%";
            for (size_t p = 0; (p = l.find(k, p)) != std::string::npos; p += v.second.size())
                l.replace(p, k.size(), v.second);
        }
        return l;
    }

    std::vector<std::string> Args(size_t i) const
    {
        std::vector<std::string> t = Tokens(Substituted(i));
        if (!t.empty())
            t.erase(t.begin());
        return t;
    }

    // SetVar's value: one argument as it is, or the rest of the line when it holds several (quotes kept).
    std::string SetVarValue(size_t i) const
    {
        std::string l = Substituted(i);
        std::vector<std::string> t = Tokens(l);
        if (t.size() <= 3)
            return t.size() == 3 ? t[2] : "";
        size_t p = l.find(t[1], l.find(t[0]) + t[0].size()) + t[1].size();
        while (p < l.size() && (l[p] == ' ' || l[p] == '\t'))
            p++;
        return l.substr(p);
    }

    // The line that closes the block opened at aiOpen ("if" -> "endif"; "select*" -> "endselect"; "for" -> "endfor"),
    // and in aiMid the first Else (if) at the same depth.
    size_t Close(size_t aiOpen, size_t aiEnd, size_t* apElse) const
    {
        std::string kOpen = Cmd(aiOpen);
        bool bIf = kOpen == "if" || kOpen == "ifnot", bFor = kOpen == "for";
        int iDepth = 0;
        if (apElse)
            *apElse = (size_t)-1;
        for (size_t i = aiOpen + 1; i < aiEnd; i++)
        {
            if (IsComment(i))
                continue;
            std::string c = Cmd(i);
            bool bOpenIf = c == "if" || c == "ifnot", bOpenSel = c.compare(0, 6, "select") == 0, bOpenFor = c == "for";
            if ((bIf && bOpenIf) || (bFor && bOpenFor) || (!bIf && !bFor && bOpenSel))
                iDepth++;
            else if ((bIf && c == "endif") || (bFor && c == "endfor") || (!bIf && !bFor && c == "endselect"))
            {
                if (iDepth == 0)
                    return i;
                iDepth--;
            }
            else if (bIf && c == "else" && iDepth == 0 && apElse && *apElse == (size_t)-1)
                *apElse = i;
        }
        return aiEnd;
    }

    bool Fail(const std::string& k)
    {
        m_kError = k;
        return false;
    }

    // An answer for the next question, or false with m_kQuestion set.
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

    // Select* commands: the question from the arguments (a leading '|' marks a default).
    Question SelectQuestion(const std::string& c, const std::vector<std::string>& a)
    {
        Question q;
        q.bMany = c.find("many") != std::string::npos;
        bool bPreview = c.find("preview") != std::string::npos, bDesc = c.find("description") != std::string::npos;
        size_t uiStep = 1 + (bPreview ? 1 : 0) + (bDesc ? 1 : 0);
        q.kTitle = a.empty() ? "" : a[0];
        for (size_t i = 1; i + uiStep - 1 < a.size(); i += uiStep)
        {
            Choice ch;
            ch.kLabel = a[i];
            if (ch.kLabel.empty())
                continue;   // an option a variable left out
            if (!ch.kLabel.empty() && ch.kLabel[0] == '|')
            {
                ch.bDefault = true;
                ch.kLabel.erase(0, 1);
            }
            if (bDesc)
                ch.kDescription = a[i + uiStep - 1];
            q.kChoices.push_back(ch);
        }
        if (!q.bMany && !q.kChoices.empty() &&
            std::none_of(q.kChoices.begin(), q.kChoices.end(), [](const Choice& x) { return x.bDefault; }))
            q.kChoices[0].bDefault = true;
        return q;
    }

    bool Condition(const std::string& c, const std::vector<std::string>& a, bool* apOut)
    {
        auto Num = [&](size_t i) { return i < a.size() ? ScriptNumber(a[i]) : 0.0; };
        if (c == "dialogyesno")
        {
            Question q;
            q.kTitle = a.empty() ? "" : a[0];
            q.kChoices = {{"Yes", "", true}, {"No", "", false}};
            std::vector<std::string> k;
            if (!Ask(q, &k))
                return false;
            *apOut = !k.empty() && k[0] == "Yes";
        }
        else if (c == "datafileexists")
            *apOut = !a.empty() && m_kEnv.fDataFileExists && m_kEnv.fDataFileExists(a[0]);
        else if (c == "pluginactive")
            *apOut = !a.empty() && m_kEnv.fPluginActive && m_kEnv.fPluginActive(a[0]);
        else if (c == "scriptextenderpresent" || c == "scriptextendernewerthan")
            *apOut = true;   // the port's own command set stands in for OBSE
        else if (c == "graphicsextenderpresent" || c == "graphicsextendernewerthan")
            *apOut = false;
        else if (c == "obmmnewerthan" || c == "versiongreaterthan")
            *apOut = !a.empty() && CompareVersions("1.1.12.0", a[0]) > 0;
        else if (c == "versionlessthan")
            *apOut = !a.empty() && CompareVersions("1.1.12.0", a[0]) < 0;
        else if (c == "oblivionnewerthan")
            *apOut = !a.empty() && CompareVersions(m_kEnv.kGameVersion, a[0]) > 0;
        else if (c == "equal")
            *apOut = a.size() >= 2 && a[0] == a[1];
        else if (c == "greaterthan" || c == "fgreaterthan")
            *apOut = Num(0) > Num(1);
        else if (c == "greaterequal" || c == "fgreaterequal")
            *apOut = Num(0) >= Num(1);
        else
            return Fail("unknown condition " + c);
        return true;
    }

    // Data files under a folder (recursively or not), normalised.
    std::vector<std::string> UnderFolder(const std::string& akFolder, bool abRecurse, bool abPlugins) const
    {
        std::string f = Norm(akFolder);
        std::vector<std::string> k;
        for (const auto& p : m_kByNorm)
        {
            if (m_kPluginSet.count(p.first) != (size_t)abPlugins)
                continue;
            if (!f.empty() && p.first.compare(0, f.size() + 1, f + "/") != 0)
                continue;
            std::string rest = f.empty() ? p.first : p.first.substr(f.size() + 1);
            if (!abRecurse && rest.find('/') != std::string::npos)
                continue;
            k.push_back(p.first);
        }
        return k;
    }

    Signal Exec(size_t aiFrom, size_t aiTo)
    {
        for (size_t i = aiFrom; i < aiTo; i++)
        {
            if (IsComment(i))
                continue;
            std::string c = Cmd(i);
            std::vector<std::string> a = Args(i);
            if (c == "if" || c == "ifnot")
            {
                size_t uiElse, uiEnd = Close(i, aiTo, &uiElse);
                if (a.empty())
                    return Fail("If without a condition"), SIG_ERROR;
                std::string kCond = Lower(a[0]);
                bool b = false;
                if (!Condition(kCond, std::vector<std::string>(a.begin() + 1, a.end()), &b))
                    return m_kError.empty() ? SIG_QUESTION : SIG_ERROR;
                if (c == "ifnot")
                    b = !b;
                Signal s = b ? Exec(i + 1, uiElse != (size_t)-1 ? uiElse : uiEnd)
                             : (uiElse != (size_t)-1 ? Exec(uiElse + 1, uiEnd) : SIG_NONE);
                if (s != SIG_NONE)
                    return s;
                i = uiEnd;
            }
            else if (c.compare(0, 6, "select") == 0)
            {
                size_t uiEnd = Close(i, aiTo, nullptr);
                std::vector<std::string> kPicked;
                if (c == "selectvar" || c == "selectstring")
                    kPicked = {c == "selectvar" ? (a.empty() ? "" : m_kVars[a[0]]) : (a.empty() ? "" : a[0])};
                else if (!Ask(SelectQuestion(c, a), &kPicked))
                    return SIG_QUESTION;
                Signal s = Cases(i + 1, uiEnd, kPicked);
                if (s != SIG_NONE && s != SIG_BREAK)
                    return s;
                i = uiEnd;
            }
            else if (c == "for")
            {
                size_t uiEnd = Close(i, aiTo, nullptr);
                Signal s = For(a, i + 1, uiEnd);
                if (s != SIG_NONE)
                    return s;
                i = uiEnd;
            }
            else if (c == "break")
                return SIG_BREAK;
            else if (c == "continue")
                return SIG_CONTINUE;
            else if (c == "exit")
                return SIG_EXIT;
            else if (c == "return")
                return SIG_RETURN;
            else if (c == "else" || c == "endif" || c == "endselect" || c == "endfor" || c == "case" || c == "default")
                continue;   // reached only through a malformed block: ignored as OBMM does
            else if (c == "setvar")
                m_kVars[a.empty() ? "" : a[0]] = SetVarValue(i);
            else if (!Command(c, a))
                return SIG_ERROR;
        }
        return SIG_NONE;
    }

    // The Case blocks of a Select whose picked labels are akPicked; Default when none matched.
    Signal Cases(size_t aiFrom, size_t aiTo, const std::vector<std::string>& akPicked)
    {
        std::vector<size_t> kHeads;
        int iDepth = 0;
        for (size_t i = aiFrom; i < aiTo; i++)
        {
            if (IsComment(i))
                continue;
            std::string c = Cmd(i);
            if (c == "if" || c == "ifnot" || c == "for" || c.compare(0, 6, "select") == 0)
                iDepth++;
            else if (c == "endif" || c == "endfor" || c == "endselect")
                iDepth--;
            else if (iDepth == 0 && (c == "case" || c == "default"))
                kHeads.push_back(i);
        }
        bool bAny = false;
        for (int iPass = 0; iPass < 2; iPass++)
            for (size_t h = 0; h < kHeads.size(); h++)
            {
                size_t i = kHeads[h];
                bool bDefault = Cmd(i) == "default";
                if (bDefault != (iPass == 1))
                    continue;
                if (bDefault && bAny)
                    continue;
                if (!bDefault)
                {
                    std::string t = m_kLines[i].substr(4);
                    while (!t.empty() && (t[0] == ' ' || t[0] == '\t'))
                        t.erase(0, 1);
                    if (t.size() >= 2 && t[0] == '"' && t.back() == '"')
                        t = t.substr(1, t.size() - 2);
                    if (std::find(akPicked.begin(), akPicked.end(), t) == akPicked.end())
                        continue;
                }
                bAny = true;
                Signal s = Exec(i + 1, h + 1 < kHeads.size() ? kHeads[h + 1] : aiTo);
                if (s != SIG_NONE && s != SIG_BREAK)
                    return s;
            }
        return SIG_NONE;
    }

    Signal For(const std::vector<std::string>& a, size_t aiFrom, size_t aiTo)
    {
        std::vector<std::string> kValues;
        std::string kVar;
        if (a.size() >= 4 && Lower(a[0]) == "count")
        {
            kVar = a[1];
            int iStart = ScriptInt(a[2]), iEnd = ScriptInt(a[3]), iStep = a.size() > 4 ? ScriptInt(a[4]) : 1;
            if (iStep == 0)
                iStep = 1;
            for (int v = iStart; iStep > 0 ? v <= iEnd : v >= iEnd; v += iStep)
                kValues.push_back(std::to_string(v));
        }
        else if (a.size() >= 3 && Lower(a[0]) == "each")
        {
            // For Each DataFile|DataFolder|PlugIn <folder> <var> [recursive]
            std::string kWhat = Lower(a[1]);
            std::string kFolder = kWhat == "plugin" ? "" : (a.size() > 3 ? a[2] : "");
            kVar = a.size() > 3 ? a[3] : a[2];
            bool bRecurse = a.size() > 4 && Lower(a[4]) == "true";
            if (kWhat == "datafolder")
            {
                std::set<std::string> kDirs;
                for (const std::string& p : UnderFolder(kFolder, true, false))
                {
                    std::string f = Norm(kFolder), rest = f.empty() ? p : p.substr(f.size() + 1);
                    size_t s = rest.find('/');
                    if (s != std::string::npos)
                        kDirs.insert((f.empty() ? "" : f + "/") + rest.substr(0, s));
                }
                kValues.assign(kDirs.begin(), kDirs.end());
            }
            else
                for (const std::string& p : UnderFolder(kFolder, bRecurse || kWhat == "plugin", kWhat == "plugin"))
                    kValues.push_back(m_kByNorm[p]);
        }
        else
            return Fail("For needs Count or Each"), SIG_ERROR;
        for (const std::string& v : kValues)
        {
            m_kVars[kVar] = v;
            Signal s = Exec(aiFrom, aiTo);
            if (s == SIG_EXIT)
                break;
            if (s != SIG_NONE && s != SIG_CONTINUE)
                return s;
        }
        return SIG_NONE;
    }

    bool Command(const std::string& c, const std::vector<std::string>& a)
    {
        auto Arg = [&](size_t i) { return i < a.size() ? a[i] : std::string(); };
        auto True = [&](size_t i) { return i < a.size() && Lower(a[i]) == "true"; };
        if (c == "message" || c == "displaytext")
            m_kNotes.push_back(Arg(0));
        else if (c == "displayimage" || c == "setdeactivationwarning")
            ;
        else if (c == "fatalerror")
            return Fail("The mod's setup stopped (FatalError).");
        else if (c == "iset" || c == "fset")
        {
            std::string kExpr;
            for (size_t i = 1; i < a.size(); i++)
                kExpr += a[i] + " ";
            Expr e(kExpr);
            double v = e.Sum();
            if (!e.bOk)
                return Fail(c + " " + kExpr + ": not an expression");
            char ac[64];
            if (c == "iset")
                snprintf(ac, sizeof(ac), "%lld", (long long)v);
            else
                snprintf(ac, sizeof(ac), "%g", v);
            m_kVars[Arg(0)] = ac;
        }
        else if (c == "stringlength")
            m_kVars[Arg(0)] = std::to_string(Arg(1).size());
        else if (c == "stringsubstring")
        {
            std::string s = Arg(1);
            size_t uiStart = (size_t)std::max(0, ScriptInt(Arg(2)));
            m_kVars[Arg(0)] = uiStart < s.size() ? s.substr(uiStart, (size_t)std::max(0, ScriptInt(Arg(3)))) : "";
        }
        else if (c == "installplugin")
            m_kPlugins.insert(Norm(Arg(0)));
        else if (c == "dontinstallplugin")
            m_kPlugins.erase(Norm(Arg(0)));
        else if (c == "installallplugins")
            m_kPlugins = m_kPluginSet;
        else if (c == "dontinstallanyplugins")
            m_kPlugins.clear();
        else if (c == "installdatafile")
        {
            if (!m_kByNorm.count(Norm(Arg(0))))
                return Fail("InstallDataFile " + Arg(0) + ": the mod has no such file");
            m_kData.insert(Norm(Arg(0)));
        }
        else if (c == "dontinstalldatafile")
            m_kData.erase(Norm(Arg(0)));
        else if (c == "installdatafolder" || c == "dontinstalldatafolder")
        {
            for (const std::string& p : UnderFolder(Arg(0), True(1), false))
            {
                if (c == "installdatafolder")
                    m_kData.insert(p);
                else
                    m_kData.erase(p);
            }
        }
        else if (c == "installalldatafiles")
        {
            for (const auto& p : m_kByNorm)
                if (!m_kPluginSet.count(p.first))
                    m_kData.insert(p.first);
        }
        else if (c == "dontinstallanydatafiles")
            m_kData.clear();
        else if (c == "copyplugin" || c == "copydatafile")
        {
            if (!m_kByNorm.count(Norm(Arg(0))))
                return Fail(std::string(c == "copyplugin" ? "CopyPlugin " : "CopyDataFile ") + Arg(0) +
                            ": the mod has no such file");
            std::string kTo = Arg(1);
            std::replace(kTo.begin(), kTo.end(), '\\', '/');
            m_kCopies.push_back({m_kByNorm[Norm(Arg(0))], kTo});
        }
        else if (c == "copydatafolder")
        {
            std::string f = Norm(Arg(0)), kTo = Arg(1);
            std::replace(kTo.begin(), kTo.end(), '\\', '/');
            while (!kTo.empty() && kTo.back() == '/')
                kTo.pop_back();
            for (const std::string& p : UnderFolder(Arg(0), True(2), false))
            {
                std::string rest = f.empty() ? m_kByNorm[p] : m_kByNorm[p].substr(f.size() + 1);
                m_kCopies.push_back({m_kByNorm[p], kTo.empty() ? rest : kTo + "/" + rest});
            }
        }
        else if (c == "editini")
        {
            std::string kSection = Arg(0);
            if (kSection.size() >= 2 && kSection[0] == '[' && kSection.back() == ']')
                kSection = kSection.substr(1, kSection.size() - 2);
            m_kIni.push_back({"Oblivion.ini", kSection, Arg(1), Arg(2)});
        }
        else if (c == "editxmlline")
        {
            XmlOp x;
            x.kFile = Arg(0);
            std::replace(x.kFile.begin(), x.kFile.end(), '\\', '/');
            x.bLine = true;
            x.iLine = ScriptInt(Arg(1));
            x.kWith = Arg(2);
            m_kXml.push_back(x);
        }
        else if (c == "editxmlreplace")
        {
            XmlOp x;
            x.kFile = Arg(0);
            std::replace(x.kFile.begin(), x.kFile.end(), '\\', '/');
            x.kFind = Arg(1);
            x.kWith = Arg(2);
            m_kXml.push_back(x);
        }
        else if (c == "editshader" || c == "setgmst" || c == "setglobal" || c.compare(0, 9, "setplugin") == 0 ||
                 c == "registerbsa" || c == "unregisterbsa" || c == "patchplugin" || c == "patchdatafile" ||
                 c == "uncheckesp" || c == "setnewloadorder")
        {
            std::string k = c;
            for (const std::string& x : a)
                k += " " + x;
            m_kNotApplied.push_back(k + " (not supported)");
        }
        else if (c == "conflictswith" || c == "dependson" || c == "conflictswithregex" || c == "dependsonregex" ||
                 c == "loadbefore" || c == "loadafter" || c == "loadearly")
            m_kNotes.push_back(c + " " + Arg(0));
        else
            return Fail("The setup uses " + c + ", which Project Septim does not support.");
        return true;
    }
};
}  // namespace

SetupResult RunObmmScript(const Source& akSource, const std::string& akScript,
                          const std::vector<std::string>& akAnswers, const SetupEnv& akEnv)
{
    Obmm k(akSource, akAnswers, akEnv);
    return k.Run(akScript);
}
}  // namespace launcher
