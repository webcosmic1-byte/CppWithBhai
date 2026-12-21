#include <string>

// Bahut simple PDF text extractor.
// Sirf wo PDFs padhta hai jisme text uncompressed (Tj / TJ) pada hota hai -
// jaise is app ke khud ke export kiye PDF. Compressed (FlateDecode) PDFs se
// text nahi nikalta, us case me khaali string milti hai.

static void unescape(std::string& out, const std::string& s) {
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c == '\\' && i + 1 < s.size()) {
            char n = s[++i];
            if (n == 'n' || n == 'r') out += '\n';
            else if (n == 't') out += ' ';
            else if (n == '(') out += '(';
            else if (n == ')') out += ')';
            else if (n == '\\') out += '\\';
            else out += n;
        } else {
            out += c;
        }
    }
}

std::string pdfText(const std::string& raw) {
    if (raw.size() < 5 || raw.compare(0, 4, "%PDF") != 0) return "";

    std::string out;
    size_t i = 0;
    while (i < raw.size()) {
        size_t a = raw.find('(', i);
        if (a == std::string::npos) break;

        size_t j = a + 1;
        std::string piece;
        while (j < raw.size()) {
            char c = raw[j];
            if (c == '\\') {
                piece += c;
                if (j + 1 < raw.size()) piece += raw[j + 1];
                j += 2;
                continue;
            }
            if (c == ')') break;
            piece += c;
            ++j;
        }
        if (j >= raw.size()) break;

        size_t k = j + 1;
        while (k < raw.size() && (raw[k] == ' ' || raw[k] == '\r' || raw[k] == '\n')) ++k;

        if (raw.compare(k, 2, "Tj") == 0 || raw.compare(k, 2, "TJ") == 0) {
            unescape(out, piece);
            out += '\n';
            i = k + 2;
        } else {
            i = j + 1;
        }
        if (out.size() > 8000) break;
    }
    return out;
}
