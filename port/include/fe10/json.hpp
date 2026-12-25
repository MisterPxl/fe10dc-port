// Minimal dependency-free JSON reader/writer (RFC 8259) for mod manifests.
// No exceptions, no RTTI, C++17 standard library only.
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fe10::json {

struct Value {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool boolean = false;
    double number = 0;
    std::string string;                                  // UTF-8
    std::vector<Value> array;
    std::vector<std::pair<std::string, Value>> object;   // members in source order

    bool is_null() const { return type == Type::Null; }
    bool is_bool() const { return type == Type::Bool; }
    bool is_number() const { return type == Type::Number; }
    bool is_string() const { return type == Type::String; }
    bool is_array() const { return type == Type::Array; }
    bool is_object() const { return type == Type::Object; }

    // Object member by exact key, or nullptr. With duplicate keys the last one wins.
    const Value* find(std::string_view key) const {
        if (type != Type::Object) return nullptr;
        for (size_t i = object.size(); i > 0; --i) {
            if (object[i - 1].first == key) return &object[i - 1].second;
        }
        return nullptr;
    }
    std::string string_or(std::string_view key, std::string_view fallback = {}) const {
        const Value* v = find(key);
        return (v && v->is_string()) ? v->string : std::string(fallback);
    }
    bool bool_or(std::string_view key, bool fallback) const {
        const Value* v = find(key);
        return (v && v->is_bool()) ? v->boolean : fallback;
    }
    double number_or(std::string_view key, double fallback) const {
        const Value* v = find(key);
        return (v && v->is_number()) ? v->number : fallback;
    }
};

// Integer-only documents must reject a fractional literal before it can round
// to an integer in the conversion to double. Mod manifests use full JSON numbers.
enum class NumberSyntax { Json, IntegerOnly };

namespace detail {

constexpr int kMaxDepth = 64;

class Parser {
public:
    Parser(std::string_view text, NumberSyntax numbers) : s_(text), numbers_(numbers) {}

    bool run(Value& out) {
        if (s_.size() >= 3 && static_cast<unsigned char>(s_[0]) == 0xEF &&
            static_cast<unsigned char>(s_[1]) == 0xBB && static_cast<unsigned char>(s_[2]) == 0xBF) {
            pos_ = 3;
        }
        skip_ws();
        if (!value(out, 0)) return false;
        skip_ws();
        if (pos_ != s_.size()) return fail("unexpected trailing characters");
        return true;
    }

    std::string message() const { return "offset " + std::to_string(errPos_) + ": " + err_; }

private:
    std::string_view s_;
    NumberSyntax numbers_;
    size_t pos_ = 0;
    size_t errPos_ = 0;
    std::string err_;

    bool fail(const char* msg) {
        if (err_.empty()) { err_ = msg; errPos_ = pos_; }
        return false;
    }
    bool at_end() const { return pos_ >= s_.size(); }
    unsigned char cur() const { return static_cast<unsigned char>(s_[pos_]); }

    void skip_ws() {
        while (pos_ < s_.size()) {
            const char c = s_[pos_];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') ++pos_;
            else break;
        }
    }

    bool literal(std::string_view word) {
        if (s_.size() - pos_ < word.size() || s_.substr(pos_, word.size()) != word) {
            return fail("invalid literal");
        }
        pos_ += word.size();
        return true;
    }

    bool value(Value& out, int depth) {
        if (at_end()) return fail("unexpected end of input");
        const char c = s_[pos_];
        switch (c) {
        case 'n': out.type = Value::Type::Null; return literal("null");
        case 't': out.type = Value::Type::Bool; out.boolean = true; return literal("true");
        case 'f': out.type = Value::Type::Bool; out.boolean = false; return literal("false");
        case '"': out.type = Value::Type::String; return string(out.string);
        case '[': return array(out, depth + 1);
        case '{': return object(out, depth + 1);
        default:
            if (c == '-' || (c >= '0' && c <= '9')) return number(out);
            return fail("unexpected character");
        }
    }

    bool array(Value& out, int depth) {
        if (depth > kMaxDepth) return fail("nesting too deep");
        out.type = Value::Type::Array;
        ++pos_;  // '['
        skip_ws();
        if (!at_end() && s_[pos_] == ']') { ++pos_; return true; }
        for (;;) {
            skip_ws();
            out.array.emplace_back();
            if (!value(out.array.back(), depth)) return false;
            skip_ws();
            if (at_end()) return fail("unexpected end of input");
            if (s_[pos_] == ',') { ++pos_; continue; }
            if (s_[pos_] == ']') { ++pos_; return true; }
            return fail("expected ',' or ']'");
        }
    }

    bool object(Value& out, int depth) {
        if (depth > kMaxDepth) return fail("nesting too deep");
        out.type = Value::Type::Object;
        ++pos_;  // '{'
        skip_ws();
        if (!at_end() && s_[pos_] == '}') { ++pos_; return true; }
        for (;;) {
            skip_ws();
            if (at_end()) return fail("unexpected end of input");
            if (s_[pos_] != '"') return fail("expected string key");
            std::string key;
            if (!string(key)) return false;
            skip_ws();
            if (at_end() || s_[pos_] != ':') return fail("expected ':'");
            ++pos_;
            skip_ws();
            out.object.emplace_back(std::move(key), Value());
            if (!value(out.object.back().second, depth)) return false;
            skip_ws();
            if (at_end()) return fail("unexpected end of input");
            if (s_[pos_] == ',') { ++pos_; continue; }
            if (s_[pos_] == '}') { ++pos_; return true; }
            return fail("expected ',' or '}'");
        }
    }

    bool number(Value& out) {
        const size_t start = pos_;
        if (s_[pos_] == '-') ++pos_;
        if (at_end()) return fail("invalid number");
        if (s_[pos_] == '0') {
            ++pos_;
        } else if (s_[pos_] >= '1' && s_[pos_] <= '9') {
            while (!at_end() && s_[pos_] >= '0' && s_[pos_] <= '9') ++pos_;
        } else {
            return fail("invalid number");
        }
        if (numbers_ == NumberSyntax::IntegerOnly && !at_end() &&
            (s_[pos_] == '.' || s_[pos_] == 'e' || s_[pos_] == 'E'))
            return fail("expected an integer literal");
        if (!at_end() && s_[pos_] == '.') {
            ++pos_;
            if (at_end() || s_[pos_] < '0' || s_[pos_] > '9') return fail("invalid number");
            while (!at_end() && s_[pos_] >= '0' && s_[pos_] <= '9') ++pos_;
        }
        if (!at_end() && (s_[pos_] == 'e' || s_[pos_] == 'E')) {
            ++pos_;
            if (!at_end() && (s_[pos_] == '+' || s_[pos_] == '-')) ++pos_;
            if (at_end() || s_[pos_] < '0' || s_[pos_] > '9') return fail("invalid number");
            while (!at_end() && s_[pos_] >= '0' && s_[pos_] <= '9') ++pos_;
        }
        const std::string copy(s_.substr(start, pos_ - start));  // NUL-terminated for strtod
        const double d = std::strtod(copy.c_str(), nullptr);     // "C" locale assumed
        if (!std::isfinite(d)) { pos_ = start; return fail("number out of range"); }
        out.type = Value::Type::Number;
        out.number = d;
        return true;
    }

    static int hex_digit(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    }

    bool hex4(unsigned& out) {
        if (s_.size() - pos_ < 4) return fail("invalid \\u escape");
        unsigned v = 0;
        for (int i = 0; i < 4; ++i) {
            const int h = hex_digit(s_[pos_ + i]);
            if (h < 0) return fail("invalid \\u escape");
            v = v * 16 + static_cast<unsigned>(h);
        }
        pos_ += 4;
        out = v;
        return true;
    }

    static void append_utf8(std::string& out, unsigned cp) {
        if (cp < 0x80) {
            out += static_cast<char>(cp);
        } else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else if (cp < 0x10000) {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xF0 | (cp >> 18));
            out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }

    // Validates one multi-byte UTF-8 sequence starting at pos_ (strict: no overlongs,
    // surrogates or values above U+10FFFF) and copies it to `out`.
    bool utf8_sequence(std::string& out) {
        const unsigned char b0 = cur();
        size_t len;
        unsigned cp;
        if (b0 >= 0xC2 && b0 <= 0xDF) { len = 2; cp = b0 & 0x1F; }
        else if (b0 >= 0xE0 && b0 <= 0xEF) { len = 3; cp = b0 & 0x0F; }
        else if (b0 >= 0xF0 && b0 <= 0xF4) { len = 4; cp = b0 & 0x07; }
        else return fail("invalid UTF-8");
        if (s_.size() - pos_ < len) return fail("invalid UTF-8");
        for (size_t i = 1; i < len; ++i) {
            const unsigned char b = static_cast<unsigned char>(s_[pos_ + i]);
            if ((b & 0xC0) != 0x80) return fail("invalid UTF-8");
            cp = (cp << 6) | (b & 0x3F);
        }
        if ((len == 3 && cp < 0x800) || (len == 4 && cp < 0x10000) || cp > 0x10FFFF ||
            (cp >= 0xD800 && cp <= 0xDFFF)) {
            return fail("invalid UTF-8");
        }
        out.append(s_.data() + pos_, len);
        pos_ += len;
        return true;
    }

    bool string(std::string& out) {
        ++pos_;  // opening quote
        out.clear();
        for (;;) {
            if (at_end()) return fail("unterminated string");
            const unsigned char c = cur();
            if (c == '"') { ++pos_; return true; }
            if (c < 0x20) return fail("control character in string");
            if (c == '\\') {
                ++pos_;
                if (at_end()) return fail("unterminated string");
                const char e = s_[pos_++];
                switch (e) {
                case '"': out += '"'; break;
                case '\\': out += '\\'; break;
                case '/': out += '/'; break;
                case 'b': out += '\b'; break;
                case 'f': out += '\f'; break;
                case 'n': out += '\n'; break;
                case 'r': out += '\r'; break;
                case 't': out += '\t'; break;
                case 'u': {
                    unsigned cp;
                    if (!hex4(cp)) return false;
                    if (cp >= 0xDC00 && cp <= 0xDFFF) { --pos_; return fail("lone surrogate"); }
                    if (cp >= 0xD800 && cp <= 0xDBFF) {
                        if (s_.size() - pos_ < 2 || s_[pos_] != '\\' || s_[pos_ + 1] != 'u') {
                            return fail("lone surrogate");
                        }
                        pos_ += 2;
                        unsigned lo;
                        if (!hex4(lo)) return false;
                        if (lo < 0xDC00 || lo > 0xDFFF) return fail("lone surrogate");
                        cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                    }
                    append_utf8(out, cp);
                    break;
                }
                default: --pos_; return fail("invalid escape");
                }
            } else if (c < 0x80) {
                out += static_cast<char>(c);
                ++pos_;
            } else if (!utf8_sequence(out)) {
                return false;
            }
        }
    }
};

inline void dump_string(std::string& out, const std::string& s) {
    static const char* hex = "0123456789abcdef";
    out += '"';
    for (const char ch : s) {
        const unsigned char c = static_cast<unsigned char>(ch);
        switch (c) {
        case '"': out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default:
            if (c < 0x20) {
                out += "\\u00";
                out += hex[c >> 4];
                out += hex[c & 15];
            } else {
                out += ch;
            }
        }
    }
    out += '"';
}

inline void dump_number(std::string& out, double d) {
    if (!std::isfinite(d)) { out += "null"; return; }
    char buf[40];
    if (d == std::floor(d) && std::fabs(d) <= 9007199254740992.0) {
        std::snprintf(buf, sizeof buf, "%lld", static_cast<long long>(d));
        out += buf;
        return;
    }
    // Shortest of 15..17 digits that round-trips.
    for (int prec = 15; prec <= 17; ++prec) {
        std::snprintf(buf, sizeof buf, "%.*g", prec, d);
        if (std::strtod(buf, nullptr) == d) break;
    }
    for (char* p = buf; *p; ++p) {
        if (*p == ',') *p = '.';  // in case the C locale was changed
    }
    out += buf;
}

inline void dump_value(std::string& out, const Value& v, int indent) {
    const auto pad = [&](int n) { out.append(static_cast<size_t>(n) * 2, ' '); };
    switch (v.type) {
    case Value::Type::Null: out += "null"; break;
    case Value::Type::Bool: out += v.boolean ? "true" : "false"; break;
    case Value::Type::Number: dump_number(out, v.number); break;
    case Value::Type::String: dump_string(out, v.string); break;
    case Value::Type::Array:
        if (v.array.empty()) { out += "[]"; break; }
        out += "[\n";
        for (size_t i = 0; i < v.array.size(); ++i) {
            pad(indent + 1);
            dump_value(out, v.array[i], indent + 1);
            out += (i + 1 < v.array.size()) ? ",\n" : "\n";
        }
        pad(indent);
        out += ']';
        break;
    case Value::Type::Object:
        if (v.object.empty()) { out += "{}"; break; }
        out += "{\n";
        for (size_t i = 0; i < v.object.size(); ++i) {
            pad(indent + 1);
            dump_string(out, v.object[i].first);
            out += ": ";
            dump_value(out, v.object[i].second, indent + 1);
            out += (i + 1 < v.object.size()) ? ",\n" : "\n";
        }
        pad(indent);
        out += '}';
        break;
    }
}

} // namespace detail

// Strict RFC 8259 parse of a complete document. Leading UTF-8 BOM is skipped.
inline std::optional<Value> parse(std::string_view text, std::string* error = nullptr,
                                  NumberSyntax numbers = NumberSyntax::Json) {
    detail::Parser parser(text, numbers);
    Value value;
    if (!parser.run(value)) {
        if (error) *error = parser.message();
        return std::nullopt;
    }
    return value;
}

// 2-space indentation, '\n' line ends, no trailing newline.
inline std::string dump(const Value& value) {
    std::string out;
    detail::dump_value(out, value, 0);
    return out;
}

} // namespace fe10::json
