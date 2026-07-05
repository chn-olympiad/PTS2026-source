#include<bits/stdc++.h>
using namespace std;
#define rint register int

int c,t,n,m,a[255],b[255],ft[255],bk[255];
bool flag;
deque<int>qa,qb;
vector<int>ans,res;
inline void dfs(deque<int>q){
    if(q.size()==qb.size()){
        if(q==qb)flag=1,res=ans;
        return ;
    }
    rint x,y;
    ans.push_back(1);
    x=q.front(),q.pop_front();
    y=q.front(),q.pop_front();
    q.push_back(x^y);
    dfs(q);
    ans.pop_back();
    q.pop_back();
    q.push_front(y);
    q.push_front(x);
    ans.push_back(2);
    x=q.back(),q.pop_back();
    y=q.back(),q.pop_back();
    q.push_front(x^y);
    dfs(q);
    ans.pop_back();
    q.pop_front();
    q.push_back(y);
    q.push_back(x);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c<=2){
        while(t--){
            cin>>n>>m;
            qa.clear(),qb.clear(),ans.clear(),flag=0;
            for(rint i=1;i<=n;i++)cin>>a[i],qa.push_back(a[i]);
            for(rint i=1;i<=m;i++)cin>>b[i],qb.push_back(b[i]);
            dfs(qa);
            if(flag){
                cout<<"Yes\n";
                for(auto i:res)cout<<i<<" ";
                cout<<"\n";
            }else cout<<"No\n";
        }
    }else if(c<=3){
        while(t--){
            cin>>n>>m;
            rint res=0;
            for(rint i=1;i<=n;i++)cin>>a[i],res^=a[i];
            for(rint i=1;i<=m;i++)cin>>b[i];
            if(res==b[1]){
                cout<<"Yes\n";
                for(rint i=1;i<n;i++)cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }
    }else if(c<=6){
        while(t--){
            cin>>n>>m;
            rint sa=0,sb=0;
            for(rint i=1;i<=n;i++)cin>>a[i],sa^=a[i];
            for(rint i=1;i<=m;i++)cin>>b[i],sb^=b[i];
            if(sa!=sb){
                cout<<"No\n";
                continue;
            }
            for(rint i=1;i<=n;i++)ft[i]=ft[i-1]^a[i];
            bk[n+1]=0;
            for(rint i=n;i>=1;i--)bk[i]=bk[i+1]^a[i];
            bool flag=0;
            for(rint cnt1=1;cnt1<n;cnt1++){
                for(rint cnt2=1;cnt1+cnt2<n;cnt2++){
                    if((n-cnt1-cnt2)&1)continue;
                    rint w=ft[cnt1]^bk[n-cnt2+1];
                    if(w==b[1]||w==b[2]){
                        rint x=cnt1,y=cnt2;
                        while(x>=2||y>=2){
                            while(x>=2)x-=2,y++;
                            while(y>=2)y-=2,x++;
                        }
                        if(x==1&&!y)flag=1;
                        if(!x&&y==1)flag=1;
                    }
                }
            }
            if(flag){
                cout<<"Yes\n";
                for(rint i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }
    }else{
        while(t--){
            cin>>n>>m;
            rint sa=0,sb=0;
            for(rint i=1;i<=n;i++)cin>>a[i],sa^=a[i];
            for(rint i=1;i<=m;i++)cin>>b[i],sb^=b[i];
            if(sa==sb){
                cout<<"Yes\n";
                for(rint i=1;i<=n-m;i++)cout<<"1 ";
                cout<<"\n";
            }else cout<<"No\n";
        }
    }
    return 0;
}