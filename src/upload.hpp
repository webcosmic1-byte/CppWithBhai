#pragma once
#include <string>

// base64 (JS FileReader ke dataURL se aata hai)
std::string b64decode(const std::string& in);
std::string b64encode(const std::string& in);

// file name se mime guess karo
std::string guessMime(const std::string& name);

// "image" | "pdf" | "text" | "other"
std::string kindOf(const std::string& mime, const std::string& name);

// text ho to content (max 6000 chars), warna khaali
std::string textPreview(const std::string& data, const std::string& mime,
                        const std::string& name);

// PDF se text nikaalne ki koshish (uncompressed PDFs only)
std::string pdfText(const std::string& raw);

// user ke message ke saath file ka text jodo (bot ko bhejne ke liye)
std::string joinFileText(const std::string& userText,
                         const std::string& fileName,
                         const std::string& fileText);
