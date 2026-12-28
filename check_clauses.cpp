// Every clause used in the UNSAT encoding must be a genuine relation:
// its support partitions into two disjoint nonempty parts with equal product.
// Exact arithmetic in unsigned __int128. Reads base-relations.txt (one clause
// per line) and cegar-clauses.json (list of lists of ints).
#include <bits/stdc++.h>
using namespace std;
using u128 = unsigned __int128;
bool genuine(const vector<int>& c) {
    int k = c.size();
    if (k < 2) return false;
    u128 total = 1;
    for (int a : c) total *= (u128)a;
    // subset X nonempty, not all, prod(X)^2 == prod(all) and prod(X)==prod(complement)
    for (long long mask = 1; mask < (1LL << k) - 1; mask++) {
        u128 p = 1;
        for (int i = 0; i < k; i++) if (mask >> i & 1) p *= (u128)c[i];
        if (p * p == total) return true;
    }
    return false;
}
int main() {
    long long checked = 0, bad = 0;
    ifstream in("base-relations.txt");
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line); vector<int> c; int x;
        while (ss >> x) c.push_back(x);
        checked++; if (!genuine(c)) { bad++; cout << "BAD base clause:"; for (int a : c) cout << ' ' << a; cout << "\n"; }
    }
    cout << "base clauses checked: " << checked << "\n";
    ifstream jin("cegar-clauses.json");
    string all((istreambuf_iterator<char>(jin)), istreambuf_iterator<char>());
    // parse integers grouped by inner brackets
    vector<int> cur; bool in_inner = false; long long jchecked = 0;
    for (size_t i = 0; i < all.size(); i++) {
        char ch = all[i];
        if (ch == '[') { if (in_inner) cur.clear(); in_inner = true; }
        else if (ch == ']') {
            if (in_inner && !cur.empty()) {
                jchecked++; if (!genuine(cur)) { bad++; cout << "BAD cegar clause:"; for (int a : cur) cout << ' ' << a; cout << "\n"; }
                cur.clear();
            }
            in_inner = false;
        } else if (isdigit(ch) && in_inner) {
            int x = 0; while (i < all.size() && isdigit(all[i])) x = x * 10 + (all[i++] - '0'); i--;
            cur.push_back(x);
        }
    }
    cout << "cegar clauses checked: " << jchecked << "\n";
    // negative controls: non-relations must be rejected
    vector<vector<int>> controls = {{2,3},{2,3,5},{4,6,35},{37,41,43}};
    for (auto& c : controls) if (genuine(c)) { cout << "FAIL control accepted\n"; return 1; }
    cout << "negative controls rejected\n";
    if (bad) { cout << "FAIL " << bad << " bad clauses\n"; return 1; }
    cout << "ALL CLAUSES GENUINE\n";
    return 0;
}
