#include "export.hpp"
#include <vector>
#include <cctype>
// export_pdf.cpp me defined
std::string makePdf(const std::string& title, const std::string& text);
static std::string htmlEscape(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '&') o += "&amp;";
        else if (c == '<') o += "&lt;";
        else if (c == '>') o += "&gt;";
        else if (c == '"') o += "&quot;";
        else o += c;
    }
    return o;
}
static std::string slug(const std::string& t) {
    std::string o;
    for (size_t i = 0; i < t.size() && o.size() < 40; ++i) {
        unsigned char c = (unsigned char)t[i];
        if (isalnum(c)) o += (char)c;
        else if (!o.empty() && o[o.size() - 1] != '_') o += '_';
    }
    if (o.empty()) o = "chat";
    return o;
}
static std::string findSvg(const std::string& text) {
    size_t a = text.find("<svg");
    if (a == std::string::npos) return "";
    size_t b = text.find("</svg>", a);
    if (b == std::string::npos) return "";
    return text.substr(a, b + 6 - a);
}
static std::string svgCard(const std::string& title, const std::string& text) {
    std::vector<std::string> lines;
    std::string cur;
    for (size_t i = 0; i < text.size(); ++i) {
        char c = text[i];
        if (c == '\n') { lines.push_back(cur); cur.clear(); continue; }
        cur += c;
        if (cur.size() >= 60) { lines.push_back(cur); cur.clear(); }
    }
    if (!cur.empty()) lines.push_back(cur);
    if (lines.size() > 28) lines.resize(28);
    std::string s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    s += "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"900\" height=\"" +
         std::to_string(90 + (int)lines.size() * 28) + "\">\n";
    s += "<rect width=\"100%\" height=\"100%\" fill=\"#0f172a\"/>\n";
    s += "<text x=\"40\" y=\"48\" fill=\"#38bdf8\" font-family=\"monospace\" font-size=\"22\">"
         + htmlEscape(title) + "</text>\n";
    for (size_t i = 0; i < lines.size(); ++i) {
        s += "<text x=\"40\" y=\"" + std::to_string(90 + (int)i * 28) +
             "\" fill=\"#e2e8f0\" font-family=\"monospace\" font-size=\"15\">"
             + htmlEscape(lines[i]) + "</text>\n";
    }
    s += "</svg>\n";
    return s;
}
static std::string htmlPage(const std::string& title, const std::string& text) {
    std::string h = "<!doctype html><html><head><meta charset=\"utf-8\"><title>";
    h += htmlEscape(title);
    h += "</title><style>body{background:#0f172a;color:#e2e8f0;font:14px/1.6 monospace;"
         "padding:24px;max-width:900px;margin:auto}pre{white-space:pre-wrap}</style></head><body>";
    h += "<h2 style=\"color:#38bdf8\">" + htmlEscape(title) + "</h2><pre>";
    h += htmlEscape(text);
    h += "</pre></body></html>";
    return h;
}
Export exportAs(const std::string& fmt, const std::string& title, const std::string& text) {
    Export e;
    std::string base = slug(title);
    if (fmt == "pdf") {
        e.body = makePdf(title, text);
        e.mime = "application/pdf";
        e.filename = base + ".pdf";
    } else if (fmt == "html") {
        e.body = htmlPage(title, text);
        e.mime = "text/html; charset=utf-8";
        e.filename = base + ".html";
    } else if (fmt == "md") {
        e.body = "# " + title + "\n\n" + text;
        e.mime = "text/markdown; charset=utf-8";
        e.filename = base + ".md";
    } else if (fmt == "svg") {
        std::string s = findSvg(text);
        if (s.empty()) s = svgCard(title, text);
        e.body = s;
        e.mime = "image/svg+xml";
        e.filename = base + ".svg";
    } else {
        e.body = text;
        e.mime = "text/plain; charset=utf-8";
        e.filename = base + ".txt";
    }
    return e;
}
