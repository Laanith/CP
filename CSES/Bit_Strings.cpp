#include <bits/stdc++.h>
using namespace std;

// Type aliases
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

// STL aliases
using vi = vector<int>;
using vll = vector<ll>;
using vvi = vector<vi>;
using vvll = vector<vll>;
using vs = vector<string>;
using vpii = vector<pii>;
using vpll = vector<pll>;
using si = set<int>;
using sll = set<ll>;
using mii = map<int, int>;
using mll = map<ll, ll>;

// Macros
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) ((int)(x).size())
#define FOR(i, a, b) for (int i = (a); i < (b); ++i)
#define ROF(i, a, b) for (int i = (a); i >= (b); --i)
#define each(x, a) for (auto &x : a)
#define YES cout << "YES\n"
#define NO cout << "NO\n"

// Constants
constexpr ll INF = (1LL << 60);
constexpr int MOD = 1e9 + 7;
constexpr int N = 2e5 + 5;

// Vector printing
template <typename T>
void pv(const vector<T> &v)
{
    for (const auto &x : v)
        cout << x << ' ';
    cout << '\n';
}

// 2D vector printing
template <typename T>
void pvv(const vector<vector<T>> &v)
{
    for (const auto &row : v)
        pv(row);
    cout << '\n';
}

// Debug printing declarations
template <typename T>
void _print(const T &x);
void _print(const string &s);
void _print(const char *s);
template <typename A, typename B>
void _print(const pair<A, B> &p);
template <typename T>
void _print(const vector<T> &v);
template <typename T>
void _print(const set<T> &s);
template <typename K, typename V>
void _print(const map<K, V> &m);

// Generic value printer
template <typename T>
void _print(const T &x)
{
    cerr << x;
}

// String printer
void _print(const string &s)
{
    cerr << '"' << s << '"';
}

// C-string printer
void _print(const char *s)
{
    cerr << '"' << s << '"';
}

// Pair printer
template <typename A, typename B>
void _print(const pair<A, B> &p)
{
    cerr << "{";
    _print(p.first);
    cerr << ", ";
    _print(p.second);
    cerr << "}";
}

// Vector printer (supports nested vectors)
template <typename T>
void _print(const vector<T> &v)
{
    cerr << "[ ";
    for (const auto &x : v)
    {
        _print(x);
        cerr << " ";
    }
    cerr << "]";
}

// Set printer
template <typename T>
void _print(const set<T> &s)
{
    cerr << "{ ";
    for (const auto &x : s)
    {
        _print(x);
        cerr << " ";
    }
    cerr << "}";
}

// Map printer
template <typename K, typename V>
void _print(const map<K, V> &m)
{
    cerr << "{ ";
    for (const auto &[k, v] : m)
    {
        _print(k);
        cerr << ": ";
        _print(v);
        cerr << " ";
    }
    cerr << "}";
}

// Multiple variable printer
template <typename T, typename... Args>
void _print(const T &x, const Args &...args)
{
    _print(x);
    cerr << " | ";
    _print(args...);
}

// Debug macro (enable with -DLOCAL)
#ifdef LOCAL
#define debug(...)                             \
    do                                         \
    {                                          \
        cerr << "[" << #__VA_ARGS__ << "] = "; \
        _print(__VA_ARGS__);                   \
        cerr << '\n';                          \
    } while (0)
#else
#define debug(...)
#endif

// Binary exponentiation is a nice CP technique they say - so its a copied implementation for my learning purposes.

/*
 * BINARY EXPONENTIATION (Exponentiation by Squaring)
 *
 * Computes (a^b) % MOD in O(log b) time.
 *
 * CORE IDEA:
 * Instead of multiplying 'a' by itself 'b' times, we repeatedly
 * square 'a' and use the binary representation of the exponent 'b'
 * to determine which powers are needed.
 *
 * MATHEMATICAL INTUITION:
 * Every integer can be represented as a sum of powers of 2.
 *
 * For example:
 *      6 = 4 + 2 = (110)₂
 *
 * Therefore:
 *      3^6 = 3^(4+2) = 3^4 * 3^2
 *
 * We generate successive powers of 'a':
 *      Initially: a = 3     -> 3^1
 *      After 1:   a = 9     -> 3^2
 *      After 2:   a = 81    -> 3^4
 *      After 3:   a = 6561  -> 3^8
 *
 * At each iteration:
 *
 * 1. CHECK THE LAST BIT OF b:
 *      (b & 1) checks whether the current exponent is odd.
 *
 *      If it is 1, the corresponding power of 'a' is needed,
 *      so multiply it into 'res':
 *          res = (res * a) % MOD;
 *
 * 2. SQUARE a:
 *      a = (a * a) % MOD;
 *
 *      This generates the next power of two:
 *      a^1 -> a^2 -> a^4 -> a^8 -> ...
 *
 * 3. RIGHT-SHIFT b:
 *      b = b >> 1;
 *
 *      This removes the last bit of the exponent, allowing
 *      us to process the next binary digit.
 *
 * DRY RUN: a = 3, b = 6
 *
 *      Initial: res = 1, a = 3, b = 6 (110)₂
 *
 *      Iteration 1: b's last bit = 0
 *          Skip multiplication.
 *          a = 9, b = 3 (11)₂
 *
 *      Iteration 2: b's last bit = 1
 *          res = 1 * 9 = 9
 *          a = 81, b = 1 (1)₂
 *
 *      Iteration 3: b's last bit = 1
 *          res = 9 * 81 = 729
 *          a = 6561, b = 0
 *
 *      Final answer = 729 = 3^6
 *
 * WHY IT WORKS:
 * The binary digits of b determine which powers of a must be
 * multiplied together. 'res' accumulates exactly those powers.
 *
 * COMPLEXITY:
 *      Time:  O(log b) -- one iteration per binary digit.
 *      Space: O(1)     -- constant auxiliary space.
 */
ll modpow(ll a, ll b)
{
    ll res = 1;
    ll iteration = 0;
    while (b)
    {
        iteration++;
        debug(iteration);
        debug(res);
        debug(a);
        debug(b);
        debug(bitset<8>(b));

        if (b & 1)
            res = (res * a) % MOD;
        a = (a * a) % MOD;
        b = b >> 1;
    }

    debug(iteration);
    debug(res);
    debug(a);
    debug(b);
    debug(bitset<8>(b));
    return res;
}

// Solve
void solve()
{
    ll n;
    cin >> n;
    ll ans = 1;
    while (n--)
    {
        ans = ((ans % MOD) * (2 % MOD)) % MOD;
    }
    cout << ans << '\n';
}

void solve_optimal()
{
    ll n;
    cin >> n;
    ll ans = modpow(2, n);
    cout << ans << '\n';
}

// Main
int main()
{
#ifdef LOCAL
    freopen("D:/Code/CP/input.txt", "r", stdin);
    freopen("D:/Code/CP/output.txt", "w", stdout);
    cerr.rdbuf(cout.rdbuf());
#endif

    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    solve_optimal();

    return 0;
}