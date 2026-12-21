#include "export.hpp"
#include <vector>
#include <sstream>
static const int MAX_CHARS = 92;
static const int LINES_PER_PAGE = 52;
static std::string latin(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c == '\t') o += ' ';
        else if (c < 128) o += (char)c;
        else o += '?';
    }
    return o;
}
static std::string esc(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '(' || c == ')' || c == '\\') { o += '\\'; o += c; }
        else if ((unsigned char)c < 32) o += ' ';
        else o += c;
    }
    return o;
}
static std::vector<std::string> wrapLines(const std::string& text) {
    std::vector<std::string> out;
    std::string cur;
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (c == '\r') continue;
        if (c == '\n') { out.push_back(cur); cur.clear(); continue; }
        cur += c;
        if ((int)cur.size() >= MAX_CHARS) {
            size_t sp = cur.rfind(' ');
            if (sp != std::string::npos && sp > 40) {
                out.push_back(cur.substr(0, sp));
                cur = cur.substr(sp + 1);
            } else {
                out.push_back(cur);
                cur.clear();
            }
        }
    }
    if (!cur.empty()) out.push_back(cur);
    return out;
}
std::string makePdf(const std::string& title, const std::string& text) {
    std::vector<std::string> lines = wrapLines(latin(title) + "\n\n" + latin(text));
    int pageCount = (int)((lines.size() + LINES_PER_PAGE - 1) / LINES_PER_PAGE);
    if (pageCount < 1) pageCount = 1;
    std::string out = "%PDF-1.4\n";
    std::vector<long> offs;
    // object numbers: 1 catalog, 2 pages, 3 font, 4+ page/content pairs
    std::string kids;
    for (int i = 0; i < pageCount; ++i) {
        if (i) kids += " ";
        kids += std::to_string(4 + i * 2) + " 0 R";
    }
    std::vector<std::string> objs;
    objs.push_back("<< /Type /Catalog /Pages 2 0 R >>");
    objs.push_back("<< /Type /Pages /Kids [" + kids + "] /Count " + std::to_string(pageCount) + " >>");
    objs.push_back("<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica /Encoding /WinAnsiEncoding >>");
    for (int p = 0; p < pageCount; ++p) {
        std::string stream = "BT /F1 11 Tf 50 800 Td 14 TL\n";
        for (int i = p * LINES_PER_PAGE; i < (p + 1) * LINES_PER_PAGE && i < (int)lines.size(); ++i)
            stream += "(" + esc(lines[i]) + ") Tj T*\n";
        stream += "ET";
        objs.push_back("<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] "
                       "/Resources << /Font << /F1 3 0 R >> >> /Contents " +
                       std::to_string(5 + p * 2) + " 0 R >>");
        objs.push_back("<< /Length " + std::to_string(stream.size()) + " >>\nstream\n" +
                       stream + "\nendstream");
    }
    for (size_t i = 0; i < objs.size(); ++i) {
        offs.push_back((long)out.size());
        out += std::to_string(i + 1) + " 0 obj\n" + objs[i] + "\nendobj\n";
    }
    long xref = (long)out.size();
    out += "xref\n0 " + std::to_string(objs.size() + 1) + "\n";
    out += "0000000000 65535 f \n";
    for (size_t i = 0; i < offs.size(); ++i) {
        char buf[32];
        snprintf(buf, sizeof(buf), "%010ld 00000 n \n", offs[i]);
        out += buf;
    }
    out += "trailer\n<< /Size " + std::to_string(objs.size() + 1) +
           " /Root 1 0 R >>\nstartxref\n" + std::to_string(xref) + "\n%%EOF\n";
    return out;
}
