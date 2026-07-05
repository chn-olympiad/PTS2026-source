#include <bits/stdc++.h>
#define For(e,e1,e2) for(int e=(e1);e<=(e2);e++)
#define For_(e,e1,e2) for(int e=(e1);e<(e2);e++)
#define Rof(e,e1,e2) for(int e=(e2);e>=(e1);e--)
#define Rof_(e,e1,e2) for(int e=(e2);e>(e1);e--)
#define LL long long
#define ULL unsigned long long
#define DB double
#define cint const int
#define cLL const long long
#define exc(e) if(e) continue
#define stop(e) if(e) break
#define ret(e) if(e) return 
#define vct vector
#define pb push_back
#define sz(ev) ((int)ev.size())
#define all(ev) ev.begin(),ev.end()
#define ft first
#define sc second
#define x0 __xx00__
#define x1 __xx11__
#define y0 __yy00__
#define y1 __yy11__
using namespace std;

void main_init()
{

}
cint N=260,M=N;
int n,m;
int a[N],b[M];
vct <int> rch,ans;
bool work(vct <int> &w)
{
    int len=sz(w);
    if(len==m) return (w==rch);
    vct <int> w2(w);
    w2.insert(w2.begin(),w2[len-1]^w2[len-2]); w2.resize(len-1);
    if(work(w2)) { ans.pb(2); return true; }
    w2.swap(w);
    w2.pb(w2[0]^w2[1]); w2.erase(w2.begin()); w2.erase(w2.begin());
    if(work(w2)) { ans.pb(1); return true; }
    return false;
}
void main_solve()
{
    // n=16,m=3;
    // For(i,1,n) a[i]=rand();
    // For(i,1,n) b[i]=rand();
    scanf("%d%d",&n,&m);
    For(i,1,n) scanf("%d",&a[i]);
    For(i,1,m) scanf("%d",&b[i]);
    if(n==m)
    {
        bool ck=true; For(i,1,n) ck&=(a[i]==b[i]);
        if(ck) printf("Yes\n\n");
        else printf("No\n");
        return ;
    }
    if(m==1)
    {
        int w=0; For(i,1,n) w^=a[i];
        if(w!=b[1]) printf("No\n");
        else
        {
            printf("Yes\n");
            For(i,1,n-1) printf("1%c"," \n"[i==n-1]);
        }
        return ;
    }
    if(n<=16)
    {
        rch.resize(m); For_(i,0,m) rch[i]=b[i+1];
        vct <int> w(n); For_(i,0,n) w[i]=a[i+1];
        ans.clear();
        work(w);
        if(ans.empty()) printf("No\n");
        else
        {
            printf("Yes\n");
            reverse(all(ans));
            For(i,1,n-m) printf("%d%c",ans[i-1]," \n"[i==n-m]);
        }
        return ;
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    main_init();
    int _tid,_; scanf("%d%d",&_tid,&_); while(_--)
        main_solve();
    return 0;
}