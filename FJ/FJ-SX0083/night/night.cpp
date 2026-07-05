#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define P pair<ll,ll> 
void read(ll& x)
{
    char ch=getchar();
    ll f=1;x=0;
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-48;
        ch=getchar();
    }
    x=x*f;
}
const ll N_=255,mod=998244353;
ll a[N_],b[N_],ty[N_],C,T,N,M;
struct E_{
    deque<ll> q;
    bool f;
    bool check()
    {
        q.clear();
        for(int i=1;i<=N;i++)
        q.push_back(a[i]);
        for(int i=1;i<=N-M;i++)
        {
            if(ty[i]==1)
            {
                ll u=q.front();
                q.pop_front();
                ll v=q.front();
                q.pop_front();
                q.push_back(u^v);
            }
            if(ty[i]==2)
            {
                ll u=q.back();
                q.pop_back();
                ll v=q.back();
                q.pop_back();
                q.push_front(u^v);
            }
        } 
        for(int i=1;i<=M;i++)
        {
            ll u=q.front();
            q.pop_front();
            if(u!=b[i])return 0;
        }
        return 1;
    }
    void dfs(ll st)
    {
        if(f)return ;
        if(st>N-M)
        {
            f=check();
            if(f){
                cout<<"Yes"<<'\n';
                for(int i=1;i<=N-M;i++)
                cout<<ty[i]<<" ";
                cout<<'\n';
            }
            return ;
        }
        ty[st]=1;
        dfs(st+1);
        ty[st]=2;
        dfs(st+1);
    }
    void main()
    {
        f=0;
        dfs(1);
        if(!f)cout<<"No"<<'\n';
    }
}E;
struct F_{
    void main()
    {
        ll sum=0;
        for(int i=1;i<=N;i++)sum^=a[i];
        if(sum==b[1])
        {
            cout<<"Yes"<<'\n';
            for(int i=1;i<=N-M;i++)cout<<"1"<<' ';
            cout<<'\n';
        }
        else cout<<"\n";
    }
}F;
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    read(C);read(T);
    while(T--)
    {
        read(N);read(M);
        for(int i=1;i<=N;i++)read(a[i]);
        for(int i=1;i<=M;i++)read(b[i]);
        if(N==M)
        {
            bool Fl=1;
            for(int i=1;i<=N;i++)if(a[i]!=b[i]){
                Fl=0;
                break;
            }
            if(Fl){
                cout<<"Yes"<<'\n';
                cout<<'\n';
            }
            else cout<<"No"<<'\n';
            continue;
        }
        // cout<<"here"<<endl;
        if(C<=2||N<=16)
        {
            // cout<<"here"<<endl;
            E.main();
            continue;
        }
        if(M==1)
        {
            F.main();
            continue;
        }
        // if(7<=C&&C<=11)
        // {
        //     B.main();
        //     continue;
        // }
        cout<<"No"<<'\n';
    }
    return 0;
}