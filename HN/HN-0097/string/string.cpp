#include <bits/stdc++.h>
#define PII std::pair<int,int>
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
#define all(v) v.begin (),v.end ()
using namespace std;
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }
std :: mt19937 rnd (time (0));

int cid , T ;
int n , k ;
std :: string s;

inline int w (int a , int b , int c)
{
    return (a + b + c) * (1 + a + b + c) / 2 - (b - n + 1) * (b - n + 1 + 1) / 2 - (b - n + 1) * c;
}
inline int w (int x)
{
    return x * (x + 1) / 2;
}
inline bool check (std :: string now)
{
    bool opt = 0;
    int len = now.size ();
    int res = 0;
    fro (l , 1 , len)
    {
        std :: string tmp = "";
        fro (r , l , len)
        {
            tmp.push_back (now[r - 1]);
            res += (tmp < s);
            if (!opt && r - l + 1 == n) opt |= (tmp == s);
        }
        if (res > k) return 0;
    }
    return (res == k && opt);
}

int res = 1001;
char arr[4005] , dw[4005];

inline int wight (int len)
{
    bool opt = 0;
    int res = 0;
    fro (l , 1 , len)
    {
        int tmp = 0;
        fro (r , l , len)
        {
            if (arr[r] == s[tmp])
            {
                if (tmp == n - 1) {opt = 1; break;}
                res++;
                tmp++;
            }
            else if (arr[r] < s[tmp])
            {
                res += len - r + 1;
                break;
            }
            else break;
        }
        if (res > k) return res;
    }
    return res;
}
inline void dfs (int now , int lst , bool tmp , int col = -1)
{
    if (lst + (!tmp) * n >= res) return ;
    if (now == 5)
    {
        if (!tmp) return ;
        if (wight (lst) == k)
        {
            res = lst;
            fro (i , 1 , lst) dw[i] = arr[i];
        }
        return ;
    }
    fro (i , 0 , std :: min (108 , res - lst))
    {
        if (col != 0)
        {
            fro (j , lst + 1 , lst + i) arr[j] = '0';
            dfs (now + 1 , lst + i , tmp , 0);
        }
        if (col != 1)
        {
            fro (j , lst + 1 , lst + i) arr[j] = '1';
            dfs (now + 1 , lst + i , tmp , 1);
        }
    }
    if (!tmp)
    {
        fro (i , lst + 1 , lst + n) arr[i] = s[i - lst - 1];
        dfs (now + 1 , lst + n , 1 , -1);
    }
}

inline void FakeMain ()
{
    std :: cin >> n >> k ;
    std :: cin >> s ;

    if (n == 1 && s == "0")
    {
        std :: cout << "Impossible\n";
        return ;
    }

    if (n <= 15 && ((cid <= 3 && cid >= 1) || (k <= 30 && n <= 5)))
    {
        int f = 0;
        for (int i = 0 ; i < s.size (); i++)
            f |= (1 << i) * (s[i] == '1');
        bool op = 0;
        std :: string ans;
        fro (len , n , 15)
        {
            for (int i = 0; i < (1 << len); i++)
            {
                bool opt = 0;
                int x = i;
                std :: string now = "";
                while (x) now.push_back ('0' + (x & 1)) , x >>= 1;
                std :: reverse (all (now));
                while (now.size () < len)  now = "0" + now;
                opt = check (now);
                if (opt)
                {
                    op = 1 , ans = now;
                    // std :: cout << now << " | ";
                    break;
                }
            }
            if (op) 
            {
                std :: cout << ans << "\n";
                // std :: cout << '\n';
                break;
            }
        }
        if (!op) std :: cout << "Impossible\n";
        return ;
    }
    else if (cid >= 7 && cid <= 9)
    {
        int res = 114514;
        int ta = 0 , tb = 0 , tc = 0;
        fro (a , 0 , 200) fro (b , n , 200) fro (c , 0 , 200)
        {
            if (a + b + c >= res) break;
            if (w (a , b , c) == k)
            {
                res = a + b + c;
                ta = a , tb = b , tc = c;
            }
        }
        if (res != 114514)
        {
            std :: string ans = "";
            fro (i , 1 , ta) ans.push_back ('0');
            fro (i , 1 , tb) ans.push_back ('1');
            fro (i , 1 , tc) ans.push_back ('0');
            std :: cout << ans << "\n";
            // if (!check (ans)) cerr << "WA" , exit (0);
            return ;
        }
        std :: cout << "Impossible\n";
        return ;
    }
    else if (cid >= 4 && cid <= 6)
    {
        // cerr << k << '\n';
        std :: string ans = "";
        int now = n , x = k / (n - 1);
        int res = -1;
        std :: vector <int> one;
        fro (i , n , n + x)
        {
            int tmp = k - (1 + n) * n / 2 + 1 - (i - n) * (n - 1);
            if (tmp < 0) continue;
            fro (a , 0 , n - 1)
            {
                fro (b , 0 , a)
                {
                    fro (c , 0 , b)
                    {
                        fro (d , 0 , c)
                        {
                            if (w (a) + w (b) + w (c) + w (d) != tmp) continue;
                            int now = (a == 0) + (b == 0) + (c == 0) + (d == 0);
                            if (now > res)
                            {
                                res = now ;
                                one.clear (); one = {i , a , b , c , d};
                            }
                        }
                    }
                }
            }
        }
        if (res == -1) std :: cout << "Impossible\n";
        else 
        {
            bool fir = 0;
            for (auto i : one)
            {
                if (!i) continue;
                int x = i;
                if (fir) ans.push_back ('1');
                fir = 1;
                while (x--) ans.push_back ('0');
            }
            // if (!check (ans)) cerr << "WA" , exit (0);
            std :: cout << ans << "\n";
        }
        return ;
    }
    else 
    {
        res = 1001;
        dfs (0 , 0 , 0);
        if (res == 1001)std :: cout << "Impossible\n";
        else 
        {
            fro (i , 1 , res) std :: cout << dw[i];
            std :: cout << "\n";
        }
        return ;
    }
}

signed main ()
{
    freopen ("string.in" , "r" , stdin);
    freopen ("string.out" , "w" , stdout);
    std::ios::sync_with_stdio (0); std::cin.tie (0); std::cout.tie (0);
    // std :: cout << 0 << " " << 50 << "\n";
    // fro (i , 1 , 50)
    // {
    //     std :: cout << 2 << " " << i << "\n";
    //     std :: cout << "11\n";
    // }
    std :: cin >> cid >> T;
    while (T--) FakeMain ();
    return 0;
}