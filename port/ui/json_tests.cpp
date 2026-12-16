#include "fe10/json.hpp"

#include <cstdio>
#include <string>

using fe10::json::Value;
using fe10::json::dump;
using fe10::json::parse;

static int failures = 0;

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "JSON test failed on line %d: %s\n", __LINE__, #condition); \
    ++failures; \
} } while (false)

static bool equal(const Value& a, const Value& b) {
    if (a.type != b.type) return false;
    switch (a.type) {
    case Value::Type::Null: return true;
    case Value::Type::Bool: return a.boolean == b.boolean;
    case Value::Type::Number: return a.number == b.number;
    case Value::Type::String: return a.string == b.string;
    case Value::Type::Array:
        if (a.array.size() != b.array.size()) return false;
        for (size_t i = 0; i < a.array.size(); ++i) if (!equal(a.array[i], b.array[i])) return false;
        return true;
    case Value::Type::Object:
        if (a.object.size() != b.object.size()) return false;
        for (size_t i = 0; i < a.object.size(); ++i) {
            if (a.object[i].first != b.object[i].first) return false;
            if (!equal(a.object[i].second, b.object[i].second)) return false;
        }
        return true;
    }
    return false;
}

static bool bad(const std::string& text) { return !parse(text).has_value(); }
static bool good(const std::string& text) { return parse(text).has_value(); }

static std::string nested(int levels) {
    return std::string(levels, '[') + std::string(levels, ']');
}

static void testTypes() {
    auto v = parse("null"); CHECK(v && v->is_null());
    v = parse("true"); CHECK(v && v->is_bool() && v->boolean);
    v = parse(" false\n"); CHECK(v && v->is_bool() && !v->boolean);
    v = parse("42"); CHECK(v && v->is_number() && v->number == 42);
    v = parse("\"hi\""); CHECK(v && v->is_string() && v->string == "hi");
    v = parse("[]"); CHECK(v && v->is_array() && v->array.empty());
    v = parse("{}"); CHECK(v && v->is_object() && v->object.empty());
    v = parse("[1, \"a\", null, [true], {\"k\": false}]");
    CHECK(v && v->array.size() == 5 && v->array[3].array[0].boolean && !v->array[4].find("k")->boolean);
    CHECK(v && v->find("k") == nullptr);  // not an object
}

static void testObjects() {
    auto v = parse("{\"b\":1,\"a\":2,\"c\":{\"x\":[1,2]}}");
    CHECK(v && v->object.size() == 3);
    CHECK(v && v->object[0].first == "b" && v->object[1].first == "a" && v->object[2].first == "c");
    CHECK(v && v->find("c")->find("x")->array.size() == 2);
    CHECK(v && v->find("zzz") == nullptr);
    v = parse("{\"k\":1,\"k\":2,\"j\":0}");
    CHECK(v && v->object.size() == 3 && v->find("k")->number == 2);
}

static void testStrings() {
    auto v = parse(R"("a\"b\\c\/d\b\f\n\r\t")");
    CHECK(v && v->string == "a\"b\\c/d\b\f\n\r\t");
    v = parse(R"("Aé€")");
    CHECK(v && v->string == "A\xC3\xA9\xE2\x82\xAC");
    v = parse(R"("😀")");
    CHECK(v && v->string == "\xF0\x9F\x98\x80");
    v = parse(R"("\u0000x")");
    CHECK(v && v->string.size() == 2 && v->string[0] == '\0');
    v = parse("\"\xC3\xA9\xF0\x9F\x98\x80\"");
    CHECK(v && v->string == "\xC3\xA9\xF0\x9F\x98\x80");
    v = parse("\"\"");
    CHECK(v && v->string.empty());

    CHECK(bad(R"("\ud83d")"));          // lone high surrogate
    CHECK(bad(R"("\ud83dx")"));
    CHECK(bad(R"("\ud83dA")"));    // high surrogate + non-low
    CHECK(bad(R"("\ude00")"));          // lone low surrogate
    CHECK(bad(R"("\u12G4")"));          // invalid hex
    CHECK(bad(R"("\u12")"));            // truncated escape
    CHECK(bad(R"("\x")"));              // invalid escape
    CHECK(bad("\"a\nb\""));             // raw control characters
    CHECK(bad(std::string("\"a\0b\"", 5)));
    CHECK(bad("\"a\tb\""));
    CHECK(bad("\"abc"));                // unterminated
    CHECK(bad("\"abc\\"));
    CHECK(bad("\"\x80\""));             // stray continuation byte
    CHECK(bad("\"\xC0\x80\""));         // overlong
    CHECK(bad("\"\xC3\""));             // truncated sequence
    CHECK(bad("\"\xE0\x80\x80\""));     // overlong 3-byte
    CHECK(bad("\"\xED\xA0\x80\""));     // UTF-8 encoded surrogate
    CHECK(bad("\"\xF4\x90\x80\x80\"")); // above U+10FFFF
    CHECK(bad("\"\xFF\""));
    CHECK(good("\"\xF4\x8F\xBF\xBF\"")); // U+10FFFF
}

static void testBom() {
    auto v = parse("\xEF\xBB\xBF{\"a\":1}");
    CHECK(v && v->find("a")->number == 1);
    CHECK(bad("\xEF\xBB\xBF"));
    CHECK(bad("\xEF\xBB\xBF\xEF\xBB\xBF{}"));
}

static void testNumbers() {
    constexpr auto integers = fe10::json::NumberSyntax::IntegerOnly;
    CHECK(parse(R"({"x":-1,"text":"1.0e3"})", nullptr, integers));
    CHECK(!parse("1.0000000000000000001", nullptr, integers));
    CHECK(!parse("[1e0]", nullptr, integers));
    auto v = parse("-0"); CHECK(v && v->number == 0);
    v = parse("0"); CHECK(v && v->number == 0);
    v = parse("1e3"); CHECK(v && v->number == 1000);
    v = parse("1.5E-2"); CHECK(v && v->number == 0.015);
    v = parse("2E+2"); CHECK(v && v->number == 200);
    v = parse("-12.25"); CHECK(v && v->number == -12.25);
    v = parse("9007199254740993"); CHECK(v && v->number == 9007199254740992.0);
    v = parse("123456789012345678901234567890"); CHECK(v && v->number > 1e29);
    v = parse("[0,-1,10]"); CHECK(v && v->array[2].number == 10);

    CHECK(bad("01"));
    CHECK(bad("-01"));
    CHECK(bad("+1"));
    CHECK(bad("1."));
    CHECK(bad(".5"));
    CHECK(bad("-"));
    CHECK(bad("1e"));
    CHECK(bad("1e+"));
    CHECK(bad("0x10"));
    CHECK(bad("NaN"));
    CHECK(bad("Infinity"));
    CHECK(bad("-Infinity"));
    CHECK(bad("1e999"));
    CHECK(bad("[1 2]"));
}

static void testRejections() {
    CHECK(bad(""));
    CHECK(bad("   "));
    CHECK(bad("[1,]"));
    CHECK(bad("{\"a\":1,}"));
    CHECK(bad("[,1]"));
    CHECK(bad("{,}"));
    CHECK(bad("// c\n1"));
    CHECK(bad("/* c */ 1"));
    CHECK(bad("[1 /* c */]"));
    CHECK(bad("'a'"));
    CHECK(bad("{'a':1}"));
    CHECK(bad("{a:1}"));
    CHECK(bad("{\"a\" 1}"));
    CHECK(bad("{\"a\":}"));
    CHECK(bad("{1:2}"));
    CHECK(bad("{\"a\":1"));
    CHECK(bad("[1"));
    CHECK(bad("nul"));
    CHECK(bad("nullx"));
    CHECK(bad("truee"));
    CHECK(bad("True"));
    CHECK(bad("{} x"));
    CHECK(bad("1 2"));
    CHECK(bad("[] ]"));
    CHECK(bad(std::string("null\0", 5)));
    CHECK(bad("\x0B" "1"));  // vertical tab is not JSON whitespace
}

static void testDepth() {
    CHECK(good(nested(64)));
    CHECK(bad(nested(65)));
    CHECK(bad(std::string(100000, '[')));  // hostile input must not overflow the stack
    std::string objs;
    for (int i = 0; i < 64; ++i) objs += "{\"a\":";
    objs += "1";
    objs += std::string(64, '}');
    CHECK(good(objs));
    std::string tooDeep = "{\"a\":" + objs + "}";
    CHECK(bad(tooDeep));
    std::string err;
    CHECK(!parse(nested(65), &err) && err.find("deep") != std::string::npos);
}

static void testErrors() {
    std::string err;
    CHECK(!parse("{\"a\" 1}", &err));
    CHECK(err == "offset 5: expected ':'");
    err.clear();
    CHECK(!parse("[1,]", &err) && err.rfind("offset 3:", 0) == 0);
    err.clear();
    CHECK(parse("[1]", &err) && err.empty());
}

static void testTruncation() {
    const std::string sample =
        "\xEF\xBB\xBF{\"id\": \"mod\\u00e9\", \"n\": [1, -2.5e3, true, false, null], "
        "\"s\": \"a\\ud83d\\ude00\\n\xC3\xA9\", \"o\": {\"k\": {}, \"l\": []}}";
    CHECK(good(sample));
    size_t accepted = 0;
    for (size_t len = 0; len < sample.size(); ++len) {
        auto v = parse(std::string_view(sample.data(), len));
        if (v) ++accepted;
    }
    CHECK(accepted == 0);  // every strict prefix of an object document is incomplete
    const std::string num = "[12345]";
    for (size_t len = 0; len <= num.size(); ++len) parse(std::string_view(num.data(), len));
}

static void testDump() {
    auto v = parse(R"({"a":[1,2.5,{"b":null}],"s":"q\"\\\n\u0001é","t":true,"e":[],"o":{},"big":9007199254740992,"neg":-3,"f":1e-7})");
    CHECK(v);
    if (!v) return;
    const std::string text = dump(*v);
    auto back = parse(text);
    CHECK(back && equal(*v, *back));
    CHECK(text.find("\\u0001") != std::string::npos);
    CHECK(text.find("\xC3\xA9") != std::string::npos);  // non-ASCII passes through
    CHECK(text.find("9007199254740992") != std::string::npos);
    CHECK(text.find("-3,") != std::string::npos);
    CHECK(text.find("\r") == std::string::npos);
    CHECK(dump(*parse("[]")) == "[]");
    CHECK(dump(*parse("{}")) == "{}");
    CHECK(dump(*parse("[1,[2]]")) == "[\n  1,\n  [\n    2\n  ]\n]");
    CHECK(dump(*parse("{\"k\":{\"x\":1}}")) == "{\n  \"k\": {\n    \"x\": 1\n  }\n}");
    CHECK(dump(*parse("1e3")) == "1000");
    CHECK(dump(*parse("0.1")) == "0.1");
    CHECK(dump(*parse("1.5e300")).find('e') != std::string::npos);

    Value dup;
    dup.type = Value::Type::Object;
    Value one; one.type = Value::Type::Number; one.number = 1;
    dup.object.emplace_back("k", one);
    dup.object.emplace_back("k", one);
    auto dupBack = parse(dump(dup));
    CHECK(dupBack && equal(dup, *dupBack));

    Value nan; nan.type = Value::Type::Number; nan.number = 0.0 / 0.0;
    CHECK(dump(nan) == "null");  // non-finite numbers cannot be written in JSON
}

static void testHelpers() {
    auto v = parse(R"({"s":"x","b":true,"n":7,"z":null,"dup":"a","dup":3})");
    CHECK(v);
    if (!v) return;
    CHECK(v->string_or("s", "d") == "x");
    CHECK(v->string_or("missing", "d") == "d");
    CHECK(v->string_or("missing").empty());
    CHECK(v->string_or("n", "d") == "d");     // wrong type
    CHECK(v->bool_or("b", false) == true);
    CHECK(v->bool_or("s", true) == true);     // wrong type
    CHECK(v->bool_or("missing", false) == false);
    CHECK(v->number_or("n", 1) == 7);
    CHECK(v->number_or("s", 1) == 1);
    CHECK(v->number_or("z", 5) == 5);
    CHECK(v->string_or("dup", "d") == "d");   // last duplicate is a number
    CHECK(v->number_or("dup", 0) == 3);
    Value arr = *parse("[1]");
    CHECK(arr.string_or("s", "d") == "d" && arr.find("s") == nullptr);
}

int main() {
    testTypes();
    testObjects();
    testStrings();
    testBom();
    testNumbers();
    testRejections();
    testDepth();
    testErrors();
    testTruncation();
    testDump();
    testHelpers();
    if (failures) {
        std::fprintf(stderr, "%d JSON test check(s) failed\n", failures);
        return 1;
    }
    std::printf("JSON tests passed\n");
    return 0;
}
