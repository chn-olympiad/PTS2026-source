/*#include<bits/stdc++.h>
//#include "perm.h"
using namespace std;
#define int long long
const int maxn=15;
int c,t;
int given[maxn]={10,2,1,4,5,0,9,8,3,7,6};
void init(int c1,int t1){
    c=c1,t=t1;
}
bool cmp(pair<int,int>a,pair<int,int>b){return a.first<b.first;}
int query(int l,int r){
    cout<<l<<" "<<r<<"\n";
    int res=0;
    map<int,int>vis;
    for(int i=l;i<=r;i++)vis[given[i]]++;
    while(vis[res])res++;
    cout<<res<<"\n";
    return res;
}
vector<int>perm(int n){
    //0-based!!!
    if(c==9||c==10){
        vector<int>ans(n);
        map<int,int>vis;
        int lst=1,id=0;vis[0]++;
        for(int i=1;i<n;i++){
            int res=query(0,i);
            ans[i]=lst;
            vis[lst]++;
            lst=res;
        }
        int cur=0;
        for(int i=0;i<n;i++){
            if(ans[i]||i==0)continue;
            while(vis[cur])cur++;
            ans[i]=cur;vis[cur]++;
        }
        return ans;
    }
    if(c==1||c==2||c==3){
        int res[maxn][maxn]={};
        vector<int>ans(n);
        map<int,int>vis;
        for(int i=0;i<n;i++){
            ans[i]=1e18;
            for(int j=i;j<n;j++){
                res[i][j]=query(i,j);
            }
        }
        for(int i=0;i<n;i++){
            for(int j=i;j<n;j++){
                if(j!=n&&res[i][j]!=res[i][j+1])ans[j+1]=min(ans[j+1],res[i][j]);
                if(i!=0&&res[i][j]!=res[i-1][j])ans[i-1]=min(ans[i-1],res[i][j]);
            }
        }
        for(int i=0;i<n;i++)vis[ans[i]]++;
        int cnt=0;
        for(int i=0;i<n;i++){
            if(ans[i]!=1e18)continue;
            while(vis[cnt])cnt++;
            ans[i]=cnt;vis[cnt]++;
        }
        return ans;
    }
    if(c==11||c==12){
        vector<int>ans(n);
        int lst=n,pos;
        for(int i=n-2;i>=0;i--){
            int res=query(0,i);
            if(res==0){pos=i+1;break;}
            ans[i+1]=res;
        }
        for(int i=1;i<=pos;i++){
            int res=query(i,n-1);
            ans[i-1]=res;
        }ans[pos]=0;
        return ans;
    }
    vector<int>ans(n);
    int pos;map<int,int>vis;
    int un[maxn]={};
    // pair<int,int>up[maxn]={};
    vector<pair<int,int> >up;
    vis[0]++;
    for(int i=n-2;i>=0;i--){
        int res=query(0,i);
        if(res==0){pos=i+1;break;}
        vis[res]++;
        ans[i+1]=res;
        if(ans[i+1]==ans[i+2]&&i+2!=n)un[i+1]=1,up.push_back(make_pair(res,i+1));
    }#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m;
const int maxn=1e5+5;
void solve(){
    if(c==1){
        map<int,int>vis;
        cin>>n>>m;
        for(int i=1;i<n;i++){
            int u,v;
            vis[u]++;vis[v]++;
        }int pos;
        for(int i=1;i<=n;i++)if(vis[i]==n-1)pos=i;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int sum1=0,sum2=0,rt;
            if(ox)sum1=1,rt=s;
            else sum1=(s==t)?1:2;
            if(oy)sum2=1;
            else sum2=(s==t)?1:2;
            if(r==1)cout<<"1\n";
            else cout<<sum1*sum2<<"\n";
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;t=1;
    while(t--)solve();
}
    for(int i=1;i<=pos;i++){
        int res=query(i,n-1);
        vis[res]++;
        ans[i-1]=res;
        if(ans[i-1]==ans[i-2]&&i-2!=-1)un[i-1]=1,up.push_back(make_pair(res,i-1));
    }ans[pos]=0;int cur=0;vector<int>num;
    for(int i=0;i<n;i++)if(!vis[i])num.push_back(i);
    sort(up.begin(),up.end(),cmp);
    for(int i=0;i<up.size();i++)ans[up[i].second]=num[i];
    // for(in#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m;
const int maxn=1e5+5;
void solve(){
    if(c==1){
        map<int,int>vis;
        cin>>n>>m;
        for(int i=1;i<n;i++){
            int u,v;
            vis[u]++;vis[v]++;
        }int pos;
        for(int i=1;i<=n;i++)if(vis[i]==n-1)pos=i;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int sum1=0,sum2=0,rt;
            if(ox)sum1=1,rt=s;
            else sum1=(s==t)?1:2;
            if(oy)sum2=1;
            else sum2=(s==t)?1:2;
            if(rt==pos){
                if(r==1)cout<<((s==t)||sum2=2)<<"\n";
                else cout<<3<<"\n";
            }
            else{
                if(r==1)cout<<sum2<<"\n";
                if(r==2)cout<<sum1<<"\n";
                else cout<<9<<"\n";
            }
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;t=1;
    while(t--)solve();
}t i=0;i<n;i++)cout<<ans[i]<<" ";cout<<"\n";
    // for(int i=0;i<num.size();i++)cout<<num[i]<<" ";cout<<"\n";
    // for(int i=0;i<up.size();i++)cout<<up[i].first<<" "<<up[i].second<<" ";
    return ans;
}
signed main(){
    init(11231231231,11);
    vector<int>ans=perm(11);
    for(int i=0;i<11;i++)for(int j=0;j<11;j++)cout<<query(given[i],given[j]);
    cout<<"\n";
    for(int i=0;i<11;i++)for(int j=0;j<11;j++)cout<<query(ans[i],ans[j]);cout<<"\n";
    for(int i=0;i<11;i++)cout<<given[i]<<" ";cout<<"\n";
    for(int i=0;i<11;i++)cout<<ans[i]<<" ";cout<<"\n";

}
*/
#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m;
const int maxn=1e5+5;
void solve(){
    if(c==1){
        map<int,int>vis;
        cin>>n>>m;
        for(int i=1;i<n;i++){
            int u,v;
            vis[u]++;vis[v]++;
        }int pos;
        for(int i=1;i<=n;i++)if(vis[i]==n-1)pos=i;
        while(m--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            int sum1=0,sum2=0,rt;
            if(ox)sum1=1,rt=s;
            else sum1=(s==t)?1:2;
            if(oy)sum2=1;
            else sum2=(s==t)?1:2;
            if(rt==pos){
                if(r==1)cout<<((s==t)||sum2=2)<<"\n";
                else cout<<3<<"\n";
            }
            else{
                if(r==1)cout<<sum2<<"\n";
                if(r==2)cout<<sum1<<"\n";
                else cout<<9<<"\n";
            }
        }
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c;t=1;
    while(t--)solve();
}
