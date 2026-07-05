#include <bits/stdc++.h>
#define int long long
#define vi std::vector<int>
#define rep(i,l,r) for(int i = (l);i <= r;++i)
#define per(i,l,r) for(int i = (l);i >= r;--i)
#define eb emplace_back
#define pb push_back
#define all(x) x.begin(),x.end()
#define All(x) x.begin()+1,x.end()

int cg;

std::string tb(int x)
{
    std::string res = "";
    while(x)
    {
        if(x & 1) res.pb('1');
        else res.pb('0');
        x /= 2;
    }
    std::reverse(all(res));
    int l = res.size();
    int nd = cg - l;
    std::string ad = "";
    rep(i,1,nd) ad.pb('0');
    return ad + res;
}

void solve()
{
    int n,m; std::cin >> n >> m;
    vi A,B;
    int x;
    rep(i,0,n-1) {std::cin >> x; A.eb(x);}
    rep(i,0,m-1) {std::cin >> x; B.eb(x);}
    cg = n-m;
    rep(i,0,(1<<cg)-1)
    {
        vi a = A, b = B;
        std::string s = tb(i);
        // std::cout << s << '\n';
        for(char c : s)
        {
            if(c == '0')
            {
                vi t;
                int cnt = 0,end = 0;
                for(int x : a)
                {
                    cnt++;
                    if(cnt > 2)
                    {
                        t.eb(x);
                    }
                    else
                    {
                        end ^= x;
                    }
                }
                t.eb(end);
                a = t;
            }
            else
            {
                vi t;
                int cnt = 0,end = 0;
                reverse(all(a));
                for(int x : a)
                {
                    cnt++;
                    if(cnt > 2)
                    {
                        t.eb(x);
                    }
                    else
                    {
                        end ^= x;
                    }
                }
                t.eb(end);
                reverse(all(t));
                a = t;
            }
            // for(int x : a) std::cout << x << ' ';
            // std::cout << '\n';
        }
        // for(int x : a) std::cout << x << ' '; std::cout << '\n';
        // for(int x : b) std::cout << x << ' '; std::cout << '\n';
        int nn = a.size(),mm = b.size();
        if(nn != mm) continue;
        int fl = 0;
        int p = 0;
        for(int x : a)
        {
            if(x != b[p]) fl = 1;
            p++;
        }
        // rep(i,0,nn-1) if(a[i] != b[i]) {fl = 1; continue;}
        if(fl) continue;
        std::cout << "Yes\n";
        for(char c : s) std::cout << (char)(c + 1) << ' ';
        std::cout << '\n';
        return ;
    }
    std::cout << "No\n";
    // std::cout << "Finished\n";
}

signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios::sync_with_stdio(0),std::cin.tie(0),std::cout.tie(0);
    int id; std::cin >> id;
    int T = 1;
    std::cin >> T;
    rep(_,1,T)
    {
        solve();
    } 
    return 0;
}

/*
题面看上去很眼熟，没什么想法
*/