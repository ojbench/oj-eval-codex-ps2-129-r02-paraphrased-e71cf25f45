#include <bits/stdc++.h>
using namespace std;

struct Variable {
    int type;
    long long int_value;
    string string_value;
};

struct Scope {
    unordered_map<string, size_t> vars;
};

static bool parse_int(const string &token, long long &value) {
    if (token.empty()) return false;
    size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        ++index;
        if (index == token.size()) return false;
    }
    long long result = 0;
    for (; index < token.size(); ++index) {
        char ch = token[index];
        if (ch < '0' || ch > '9') return false;
        result = result * 10 + (ch - '0');
    }
    value = negative ? -result : result;
    return true;
}

static bool parse_string_literal(const string &token, string &value) {
    if (token.size() < 2 || token.front() != '"' || token.back() != '"') return false;
    value = token.substr(1, token.size() - 2);
    return true;
}

static vector<string> tokenize(const string &line) {
    vector<string> tokens;
    string current;
    bool in_quotes = false;
    for (size_t index = 0; index < line.size(); ++index) {
        char ch = line[index];
        if (ch == '"') {
            current.push_back(ch);
            in_quotes = !in_quotes;
        } else if (ch == ' ' && !in_quotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) tokens.push_back(current);
    return tokens;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<Variable> variables;
    variables.reserve(n);
    vector<Scope> scopes;
    scopes.reserve(128);
    scopes.push_back({});

    auto resolve = [&](const string &name) -> int {
        for (int level = (int)scopes.size() - 1; level >= 0; --level) {
            auto it = scopes[level].vars.find(name);
            if (it != scopes[level].vars.end()) return (int)it->second;
        }
        return -1;
    };

    string line_text;
    getline(cin, line_text);
    for (int line = 0; line < n; ++line) {
        getline(cin, line_text);
        while (line_text.empty() && cin.good()) getline(cin, line_text);
        vector<string> tokens = tokenize(line_text);
        if (tokens.empty()) continue;
        const string &op = tokens[0];
        if (op == "Indent") {
            scopes.push_back({});
        } else if (op == "Dedent") {
            if (scopes.size() == 1) {
                cout << "Invalid operation\n";
            } else {
                scopes.pop_back();
            }
        } else if (op == "Declare") {
            if (tokens.size() != 4) {
                cout << "Invalid operation\n";
                continue;
            }
            const string &type_token = tokens[1];
            const string &name = tokens[2];
            const string &value_token = tokens[3];
            int type = (type_token == "int") ? 0 : 1;
            if (scopes.back().vars.count(name)) {
                cout << "Invalid operation\n";
                continue;
            }
            Variable var;
            var.type = type;
            bool ok = false;
            if (type == 0) {
                long long value = 0;
                ok = parse_int(value_token, value);
                if (ok) var.int_value = value;
            } else {
                string value;
                ok = parse_string_literal(value_token, value);
                if (ok) var.string_value = move(value);
            }
            if (!ok) {
                cout << "Invalid operation\n";
                continue;
            }
            variables.push_back(move(var));
            scopes.back().vars.emplace(name, variables.size() - 1);
        } else if (op == "Add") {
            if (tokens.size() != 4) {
                cout << "Invalid operation\n";
                continue;
            }
            const string &result_name = tokens[1];
            const string &left_name = tokens[2];
            const string &right_name = tokens[3];
            int result_idx = resolve(result_name);
            int left_idx = resolve(left_name);
            int right_idx = resolve(right_name);
            if (result_idx < 0 || left_idx < 0 || right_idx < 0) {
                cout << "Invalid operation\n";
                continue;
            }
            if (variables[result_idx].type != variables[left_idx].type || variables[left_idx].type != variables[right_idx].type) {
                cout << "Invalid operation\n";
                continue;
            }
            if (variables[result_idx].type == 0) {
                variables[result_idx].int_value = variables[left_idx].int_value + variables[right_idx].int_value;
            } else {
                variables[result_idx].string_value = variables[left_idx].string_value + variables[right_idx].string_value;
            }
        } else if (op == "SelfAdd") {
            if (tokens.size() != 3) {
                cout << "Invalid operation\n";
                continue;
            }
            const string &name = tokens[1];
            const string &value_token = tokens[2];
            int idx = resolve(name);
            if (idx < 0) {
                cout << "Invalid operation\n";
                continue;
            }
            if (variables[idx].type == 0) {
                long long value = 0;
                if (!parse_int(value_token, value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                variables[idx].int_value += value;
            } else {
                string value;
                if (!parse_string_literal(value_token, value)) {
                    cout << "Invalid operation\n";
                    continue;
                }
                variables[idx].string_value += value;
            }
        } else if (op == "Print") {
            if (tokens.size() != 2) {
                cout << "Invalid operation\n";
                continue;
            }
            const string &name = tokens[1];
            int idx = resolve(name);
            if (idx < 0) {
                cout << "Invalid operation\n";
                continue;
            }
            cout << name << ':';
            if (variables[idx].type == 0) {
                cout << variables[idx].int_value << '\n';
            } else {
                cout << variables[idx].string_value << '\n';
            }
        }
    }
    return 0;
}
