#include "store.hpp"
#include <map>
#include <mutex>
#include <cstdlib>
#include <ctime>

static std::map<std::string, Blob> g_store;
static std::mutex g_mu;
static long g_counter = 0;

std::string newId(const std::string& prefix) {
    std::lock_guard<std::mutex> lk(g_mu);
    g_counter++;
    long r = (long)(rand() % 100000);
    return prefix + std::to_string(g_counter) + "_" + std::to_string(r);
}

std::string storePut(const std::string& name, const std::string& mime, const std::string& data) {
    std::string id = newId("f");
    Blob b;
    b.name = name;
    b.mime = mime;
    b.data = data;
    std::lock_guard<std::mutex> lk(g_mu);
    g_store[id] = b;
    return id;
}

bool storeGet(const std::string& id, Blob& out) {
    std::lock_guard<std::mutex> lk(g_mu);
    std::map<std::string, Blob>::iterator it = g_store.find(id);
    if (it == g_store.end()) return false;
    out = it->second;
    return true;
}

size_t storeCount() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_store.size();
}
