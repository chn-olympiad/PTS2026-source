#include <bits/stdc++.h>
#define PII std::pair<int,int>
#define fro(i,a,b) for (int i = (a); i <= (b); i++)
#define all(v) v.begin (),v.end ()
using namespace std;
inline void chkmin (int& x , int y) { (x > y) && (x = y); }
inline void chkmax (int& x , int y) { (x < y) && (x = y); }
namespace IO
{
    char buf[1 << 22] , *p1 = buf , *p2 = buf;
    #define getc (p1 == p2 && ((p2 = p1 + fread (buf , 1 , 1 << 21 , stdin)) , p1 == p2) ? EOF : *p1++)
    inline int read ()
    {
        int f = 1 , s = 0; char c = getc ;
        while (!isdigit (c)) { if (c == '-') f = -f; c = getc ; }
        while (isdigit (c)) { s = s * 10 + c - '0'; c = getc ; }
        return f * s;
    }
};
using IO :: read;
std :: mt19937 rnd (time (0));
const int N = 1e5 + 5;

int c , t;
int n , m ;
int a[N] , b[N];
int ans[N] ;

inline void fa ()
{
    n = read () , m = read ();
    fro (i , 1 , n) a[i] = read ();
    fro (i , 1 , m) b[i] = read ();
    static std :: vector <int> arr;
    

    int R = 5000000 / n ;
    fro (oooo , 1 , R)
    {
        arr.clear ();
        fro (i, 1 , n) arr.push_back (a[i]);
        int x = n - m;
        int tot = 0;
        while (x--)
        {
            if (rnd () & 1)
            {
                arr.insert (arr.begin () , (arr.back () ^ arr[arr.size () - 2]));
                arr.pop_back () , arr.pop_back ();
                ans[++tot] = 2;
            }
            else 
            {
                arr.push_back (arr[0] ^ arr[1]);
                arr.erase (arr.begin ());
                arr.erase (arr.begin ());
                ans[++tot] = 1;
            }
        }
        bool ans = 1;
        fro (i , 1 , m) if (arr[i - 1] != b[i]) ans = 0;
        if (ans)
        {
            puts ("Yes");
            fro (i , 1 , tot) std :: cout << ::ans[i] << " ";
            std :: cout << "\n";
            return ;
        }
    }
    puts ("No");
}

signed main ()
{

    freopen ("night.in" , "r" , stdin);
    freopen ("night.out" , "w" , stdout);
    c = read () , t = read ();
    fro (i , 1 , t) fa ();
    return 0;
}