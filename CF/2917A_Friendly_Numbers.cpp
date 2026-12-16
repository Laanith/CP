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

int sumOfDigits(long long n)
{
    // Handle negative numbers safely
    n = std::abs(n);

    int sum = 0;
    while (n > 0)
    {
        sum += n % 10; // Extract the last digit and add to sum
        n /= 10;       // Remove the last digit
    }
    return sum;
}

/* SOLUTION EXPLANATION

This is a good problem to practise mathematical observation and brute force optimisation. The key is to realise that **you don't need to search for&#x20;**`y`**&#x20;over a large range.**

Let's derive it.

## **1. Start with the equation**

The problem defines:

\\[ y-d(y)=x \\]

Rearrange:

\\[ \boxed{y=x+d(y)} \\]

We know:

- `x` is given.
- `y` is unknown.
- `d(y)` is the sum of digits of `y`.

The interesting observation is that the difference between `y` and `x` is very small relative to their magnitude.

## **2. Establish an upper bound**

The constraints say:

\\[ 1 \leq x \leq 10^9 \\]

What is the maximum possible digit sum of `y`?

Since:

\\[ d(y) \leq 9 \times \text{number of digits in }y \\]

We can establish that `y` cannot reach \\(10^{10}\\).

For such a number, the difference \\(y-x\\) would be enormous, whereas its digit sum would be at most 90.

Therefore, `y` has at most 10 digits, giving:

\\[ 1 \leq d(y) \leq 90 \\]

Consequently:

\\[ \boxed{x+1 \leq y \leq x+90} \\]

## **3. Reduce the problem to brute force**

Instead of searching for `y`, enumerate the possible digit sums.

Let:

\\[ k=d(y) \\]

Then:

\\[ y=x+k \\]

For every \\(k\\) from 1 to 90, check:

\\[ \boxed{d(x+k)=k} \\]

If the equality holds, we've found a friendly number.

That's it. At most 90 iterations per test case.

## **4. Think about the implementation**

You need just one helper function:

```
int digitSum(int n) {
    int sum = 0;

    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }

    return sum;
}
```

And your `solve()` will conceptually look like:

```
void solve() {
    int x;
    cin >> x;

    int ans = 0;

     Enumerate possible digit sums
     Check whether digitSum(x + k) == k

    cout << ans << '\n';
}
```

## **5. Test your understanding**

Take the second sample:

\\[ x=18 \\]

For \\(k=1\\):

\\[ d(18+1)=d(19)=10 \\]

Not a match.

For \\(k=2\\):

\\[ d(20)=2 \\]

Match!

For \\(k=3\\):

\\[ d(21)=3 \\]

Match!

This continues through \\(k=11\\):

\\[ d(29)=11 \\]

So there are 10 friendly numbers.

**Your turn:** Complete the loop in `solve()` and try the three sample cases.

The complexity should be:

\\[ O(90 \times 10 \times T) \\]

The extra factor of 10 comes from calculating the digit sum.

You don't need binary search, sorting, maps, or any sophisticated data structure here. Just mathematical bounding and enumeration.
*/

// Solve
void solve()
{
    ll x;
    cin >> x;

    ll ans = 0;

    // Enumerate possible digit sums
    // Check whether digitSum(x + k) == k
    for (ll k = 1; k <= 90; k++)
    {
        if (sumOfDigits(x + k) == k)
        {
            ans++;
        }
    }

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

    int t = 1;
    cin >> t;
    while (t--)
    {
        cout << " y : " << t << " | d(y) : " << sumOfDigits(t) << " | x : " << t - sumOfDigits(t) << endl;
    }

    return 0;
}