#include "upload.hpp"
#include <cctype>

static int b64val(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

std::string b64decode(const std::string& in) {
    std::string out;
    int buf = 0, bits = 0;
    for (size_t i = 0; i < in.size(); ++i) {
        char c = in[i];
        if (c == '=' || c == '\n' || c == '\r') continue;
        int v = b64val(c);
        if (v < 0) continue;
        buf = (buf << 6) | v;
        bits += 6;
        if (bits >= 8) {
            bits -= 8;
            out += (char)((buf >> bits) & 0xFF);
        }
    }
    return out;
}

static const char* B64T = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

std::string b64encode(const std::string& in) {
    std::string out;
    int buf = 0, bits = 0;
    for (size_t i = 0; i < in.size(); ++i) {
        buf = (buf << 8) | (unsigned char)in[i];
        bits += 8;
        while (bits >= 6) {
            bits -= 6;
            out += B64T[(buf >> bits) & 0x3F];
        }
    }
    if (bits > 0) out += B64T[(buf << (6 - bits)) & 0x3F];
    while (out.size() % 4) out += '=';
    return out;
}

std::string guessMime(const std::string& name) {
    size_t d = name.rfind('.');
    std::string e = (d == std::string::npos) ? "" : name.substr(d + 1);
    for (size_t i = 0; i < e.size(); ++i) e[i] = (char)tolower((unsigned char)e[i]);
    if (e == "png") return "image/png";
    if (e == "jpg" || e == "jpeg") return "image/jpeg";
    if (e == "gif") return "image/gif";
    if (e == "webp") return "image/webp";
    if (e == "svg") return "image/svg+xml";
    if (e == "pdf") return "application/pdf";
    if (e == "txt" || e == "md" || e == "csv" || e == "log") return "text/plain";
    if (e == "html" || e == "htm") return "text/html";
    if (e == "css") return "text/css";
    if (e == "js") return "text/javascript";
    if (e == "json") return "application/json";
    if (e == "cpp" || e == "c" || e == "hpp" || e == "h") return "text/plain";
    return "application/octet-stream";
}

std::string kindOf(const std::string& mime, const std::string& name) {
    if (mime.compare(0, 6, "image/") == 0) return "image";
    if (mime == "application/pdf") return "pdf";
    if (mime.compare(0, 5, "text/") == 0) return "text";
    if (mime == "application/json") return "text";
    (void)name;
    return "other";
}

std::string textPreview(const std::string& data, const std::string& mime,
                        const std::string& name) {
    if (kindOf(mime, name) != "text") return "";
    if (data.size() > 6000) return data.substr(0, 6000);
    return data;
}

std::string joinFileText(const std::string& userText,
                         const std::string& fileName,
                         const std::string& fileText) {
    if (fileText.empty()) return userText;
    std::string s = userText;
    s += "\n\n--- attached file: " + fileName + " ---\n";
    s += fileText;
    s += "\n--- end of file ---";
    return s;
}
