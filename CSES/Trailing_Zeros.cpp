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

// Solve
void solve()
{
    ll n;
    cin >> n;
    ll twoCount = 0, fiveCount = 0;
    for (ll i = 1; i <= n; i++)
    {
        ll t1 = i, t2 = i;
        while (t1 % 2 == 0)
        {
            twoCount++;
            t1 /= 2;
        }
        while (t2 % 5 == 0)
        {
            fiveCount++;
            t2 /= 5;
        }
    }
    cout << min(twoCount, fiveCount) << endl;
}

void solve_optimal()
{
    ll n;
    cin >> n;
    // Two's prime factors are more in number than five - so we just have to count 5's prime factors.
    ll count = 0;
    ll i = 5;
    while (i <= n)
    {
        count += (1LL * n / i);
        i *= 5;
    }
    cout << count << '\n';
}

void solve_better_optimal()
{
    ll n;
    cin >> n;
    ll count = 0;
    while (n >= 5)
    {
        n /= 5;
        count += n;
    }

    cout << count << '\n';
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

    solve_better_optimal();

    return 0;
}