#pragma once
#include <string>

struct Blob {
    std::string name;
    std::string mime;
    std::string data;
};

// naya id banao (prefix + counter + random)
std::string newId(const std::string& prefix);

// file/message rakho, id wapas milta hai
std::string storePut(const std::string& name, const std::string& mime, const std::string& data);

// id se nikalo
bool storeGet(const std::string& id, Blob& out);

// kitna data pada hai (debug ke liye)
size_t storeCount();
