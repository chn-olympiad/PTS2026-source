#include <bits/stdc++.h>
#define int long long
#define rep(i,l,r) for(int i = (l);i <= r;++i)
#define per(i,l,r) for(int i = (l);i >= r;--i)
#define eb emplace_back
#define pb push_back
#define all(x) x.begin(),x.end()
#define All(x) x.begin()+1,x.end()

bool bj(std::string s,std::string t)
{
    int n = std::min((int)s.size(),(int)t.size());
    rep(i,0,n-1)
    {
        if(s[i] < t[i]) return 1;
        if(s[i] > t[i]) return 0;
    }
    return ((int)s.size() < (int)t.size());
}

namespace Brute
{
    int n,k; std::string s;
    int len;
    bool ck(std::string ss)
    {
        int res = 0;
        rep(i,0,ss.size()-1)
            rep(j,i,ss.size()-1)
            {
                std::string t = "";
                rep(_,i,j) t.pb(ss[_]);
                if(bj(ss,t)) res++;
                // std::cout << t << '\n';
            }
        // if(res == k) std::cout << "cked\n";
        // std::cout << res << '\n';
        return (res == k);
    }
    std::string tb(int x,int i)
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
        int nd = i - l;
        std::string ad = "";
        rep(i,1,nd) ad.pb('0');
        return ad + res;
    }
    void solve()
    {
        std::string ans = ""; len = 0;
        std::cin >> n >> k >> s;

        rep(i,1,15)
        {
            rep(tot,0,(1<<i)-1)
            {
                std::string tt = tb(tot,i);
                // std::cout << tt << '\n';
                if(ck(tt))
                {
                    std::cout << tt << '\n';
                    return ;
                }
            }
        }
        
        std::cout << "Impossible\n";

        // std::cout << "Finished\n";
    }
};

signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios::sync_with_stdio(0),std::cin.tie(0),std::cout.tie(0);
    int T = 1; int id;

    // int x; std::cin >> x;
    // std::cout << Brute::tb(x) << '\n';

    std::cin >> id;
    std::cin >> T;
    while(T--)
    {
        if(0 <= id && id <= 3) Brute::solve();
    }
    // Brute::ck("101");
    return 0;
}

/*
字符串，但是我不会
*/