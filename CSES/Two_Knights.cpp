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

/*
 * PROBLEM: Two Knights (CSES)
 *
 * OBJECTIVE:
 * For every k = 1, 2, ..., n, count the number of ways to place
 * two knights on a k x k chessboard such that they do not
 * attack each other.
 *
 * ------------------------------------------------------------
 * 1. COMBINATORIAL APPROACH: COUNT THE COMPLEMENT
 * ------------------------------------------------------------
 *
 * Instead of directly counting non-attacking configurations,
 * count ALL possible placements and subtract the attacking ones.
 *
 * Total squares = k * k
 *
 * We need to select 2 distinct squares for two indistinguishable
 * knights. Therefore, order does not matter.
 *
 * Total possible placements:
 *
 *              C(k*k, 2)
 *
 *           = (k*k * (k*k - 1)) / 2
 *
 * ------------------------------------------------------------
 * 2. COUNTING ATTACKING CONFIGURATIONS
 * ------------------------------------------------------------
 *
 * A knight attacks another knight when the displacement between
 * their positions is either:
 *
 *      (delta_row, delta_col) = (1, 2)
 *                     OR
 *      (delta_row, delta_col) = (2, 1)
 *
 * There are two distinct orientations of this L-shaped pattern.
 * Each orientation has two possible directions.
 *
 * We count the number of valid positions for one orientation
 * and use symmetry for the remaining orientations.
 *
 * ------------------------------------------------------------
 * 3. UNDERSTANDING POSITION COUNTING (5 x 5 EXAMPLE)
 * ------------------------------------------------------------
 *
 * Consider this fixed knight arrangement:
 *
 *      K . .
 *      . . K
 *
 * The pattern occupies:
 *      - 2 consecutive rows
 *      - 3 consecutive columns
 *
 * Horizontal positioning:
 *      The pattern occupies 3 columns on a 5-column board.
 *      Possible starting columns = 5 - 3 + 1 = 3.
 *
 *      Starting column 1 -> columns 1, 2, 3
 *      Starting column 2 -> columns 2, 3, 4
 *      Starting column 3 -> columns 3, 4, 5
 *
 * Vertical positioning:
 *      The pattern occupies 2 rows on a 5-row board.
 *      Possible starting rows = 5 - 2 + 1 = 4.
 *
 *      Starting row 1 -> rows 1, 2
 *      Starting row 2 -> rows 2, 3
 *      Starting row 3 -> rows 3, 4
 *      Starting row 4 -> rows 4, 5
 *
 * WHY MULTIPLICATION?
 *
 * Every horizontal placement can be combined with every
 * vertical placement.
 *
 * This is the Fundamental Counting Principle (Product Rule).
 *
 * Number of configurations for this orientation:
 *
 *              3 * 4 = 12
 *
 * Generalizing for a k x k board:
 *
 *      Horizontal positions = k - 2
 *      Vertical positions   = k - 1
 *
 *      Configurations = (k - 2) * (k - 1)
 *
 * ------------------------------------------------------------
 * 4. ACCOUNTING FOR ALL ORIENTATIONS
 * ------------------------------------------------------------
 *
 * The knight's movement has four directional arrangements:
 *
 *      1. Right 2, Down 1
 *      2. Right 2, Up 1
 *      3. Down 2, Right 1
 *      4. Down 2, Left 1
 *
 * By symmetry, each arrangement has:
 *
 *              (k - 2) * (k - 1)
 *
 * possible placements.
 *
 * Therefore, total attacking pairs:
 *
 *              4 * (k - 1) * (k - 2)
 *
 * IMPORTANT:
 * We count each unordered attacking pair exactly once.
 * The four orientations describe distinct relative positions,
 * not the two knights taking turns attacking each other.
 *
 * ------------------------------------------------------------
 * 5. FINAL FORMULA
 * ------------------------------------------------------------
 *
 * Non-attacking placements =
 *
 *      Total placements - Attacking placements
 *
 *      = C(k*k, 2) - 4 * (k - 1) * (k - 2)
 *
 *      = [k*k * (k*k - 1)] / 2
 *                        - 4 * (k - 1) * (k - 2)
 *
 * ------------------------------------------------------------
 * 6. DRY RUN
 * ------------------------------------------------------------
 *
 *      Board    Total       Attacking       Valid
 *      1 x 1      0             0              0
 *      2 x 2      6             0              6
 *      3 x 3     36             8             28
 *      4 x 4    120            24             96
 *      5 x 5    300            48            252
 *
 * For a 5 x 5 board specifically:
 *
 *      Total placements = C(25, 2) = 300
 *      Attacking pairs  = 4 * 3 * 4 = 48
 *      Valid placements = 300 - 48 = 252
 *
 * ------------------------------------------------------------
 * 7. COMPLEXITY
 * ------------------------------------------------------------
 *
 * We calculate the answer independently for every board size.
 *
 * Time Complexity:  O(n)
 * Auxiliary Space:  O(1)
 *
 * Use long long (64-bit integer) for intermediate calculations
 * to avoid integer overflow.
 *
 * KEY TAKEAWAY:
 * When directly counting valid configurations is difficult,
 * consider counting all configurations and subtracting invalid
 * configurations.
 *
 * For grid problems, identify the smallest pattern that defines
 * the condition, count its horizontal and vertical placements,
 * and multiply when every choice can be combined with every
 * other choice.
 */

ll countPositions(ll n)
{
    if (n == 1)
        return 0;
    return (1LL * n * n * (n * n - 1)) / 2 - 4 * (1LL * (n - 1) * (n - 2));
}

// Solve
void solve()
{
    ll n, i = 0;
    cin >> n;
    while (++i <= n)
    {
        cout << countPositions(i) << '\n';
    }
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

    solve();

    return 0;
}