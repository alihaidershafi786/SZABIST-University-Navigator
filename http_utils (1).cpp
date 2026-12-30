#include "http_utils.h"
#include "student_directory.h"

#include <fstream>
#include <sstream>
#include <vector>

#ifdef _WIN32
void close_socket(socket_t s) { closesocket(s); }
#else
void close_socket(socket_t s) { close(s); }
#endif

std::string jsonEscape(const std::string& s) {
    std::string o;
    for (unsigned char c : s) {
        switch (c) {
            case '"': o += "\\\""; break;
            case '\\': o += "\\\\"; break;
            case '\n': o += "\\n"; break;
            case '\r': o += "\\r"; break;
            case '\t': o += "\\t"; break;
            default: if (c >= 32) o += (char)c;
        }
    }
    return o;
}

std::string studentsJson(const std::vector<Student>& v) {
    std::string out = "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) out += ",";
        out += "{\"name\":\"" + jsonEscape(v[i].name) +
               "\",\"roll\":\"" + v[i].roll +
               "\",\"section\":\"" + v[i].section +
               "\",\"program\":\"" + v[i].program + "\"}";
    }
    return out + "]";
}

std::string extractJsonString(const std::string& body, const std::string& key) {
    std::string needle = "\"" + key + "\"";
    size_t p = body.find(needle);
    if (p == std::string::npos) return "";

    p = body.find(':', p + needle.size());
    if (p == std::string::npos) return "";

    p = body.find('"', p + 1);
    if (p == std::string::npos) return "";

    std::string out;
    bool esc = false;

    for (++p; p < body.size(); ++p) {
        char c = body[p];

        if (esc) {
            switch (c) {
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                default: out += c;
            }
            esc = false;
        }
        else if (c == '\\') esc = true;
        else if (c == '"') break;
        else out += c;
    }
    return out;
}

std::string mimeType(const std::string& path) {
    if (path.size() >= 5 && path.substr(path.size()-5) == ".html")
        return "text/html; charset=utf-8";
    if (path.size() >= 4 && path.substr(path.size()-4) == ".css")
        return "text/css; charset=utf-8";
    if (path.size() >= 3 && path.substr(path.size()-3) == ".js")
        return "application/javascript; charset=utf-8";
    if (path.size() >= 4 && path.substr(path.size()-4) == ".jpeg")
        return "image/jpeg";
    if (path.size() >= 4 && path.substr(path.size()-4) == ".png")
        return "image/png";
    return "application/octet-stream";
}

std::string readFile(const std::string& path, bool binary) {
    std::ifstream f(path, binary ? std::ios::binary : std::ios::in);
    if (!f) return "";
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void sendResponse(socket_t client, int status, const std::string& type, const std::string& body) {
    std::string label =
        status == 200 ? "OK" :
        status == 400 ? "Bad Request" :
        status == 404 ? "Not Found" : "Internal Server Error";

    std::ostringstream h;
    h << "HTTP/1.1 " << status << " " << label
      << "\r\nContent-Type: " << type
      << "\r\nContent-Length: " << body.size()
      << "\r\nAccess-Control-Allow-Origin: *"
      << "\r\nConnection: close\r\n\r\n";

    std::string packet = h.str() + body;
    size_t sent = 0;

    while (sent < packet.size()) {
#ifdef _WIN32
        int n = send(client, packet.data() + sent,
                     (int)(packet.size() - sent), 0);
#else
        ssize_t n = send(client, packet.data() + sent,
                         packet.size() - sent, 0);
#endif
        if (n <= 0) break;
        sent += (size_t)n;
    }
}
