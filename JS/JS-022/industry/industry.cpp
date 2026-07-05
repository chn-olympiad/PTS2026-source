#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
int c,n,m;
vector<int>ljb[100005],ljb1[100005];
int qwq;
int check(int x,int y){
    if(x==qwq){
        if(y==qwq)return 1;
        else return 2;
    }else{
        if(y==qwq)return 2;
        else if(x==y)return 1;
        else return 3;
    }
}
bool cmp(int x,int y){
    for(int i=0;i<min(ljb1[x].size(),ljb1[y].size());i++){
        if(cmp(ljb1[x][i],ljb1[y][i]))return 1;
        if(cmp(ljb1[y][i],ljb1[x][i]))return 0;
    }
    return ljb1[x].size()>ljb1[y].size();
}
void f(int wz,int pa){
    for(int i=0;i<ljb[wz].size();i++){
        int t=ljb[wz][i];
        if(t!=pa){
            f(t,wz);
            ljb1[wz].pb(t);
        }
    }
    sort(ljb1[wz].begin(),ljb1[wz].end(),cmp);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>n;
    if(c==1){
        int la=0,la1=0;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ljb[u].pb(v);
            ljb[v].pb(u);
            if(i==1)la=u,la1=v;
            if(i==2){
                if(u==la||v==la)la1=-1;
                else la=la1;
            }
        }
        qwq=la;
        //cerr<<qwq<<"???\n";
        cin>>m;
        while(m--){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            int cnt1=0;
            for(int i=s;i;){
                //cerr<<i<<"&&&\n";
                int cnt=0;
                cnt1++;
                for(int j=(oy?s:t);j;){
                    //cerr<<j<<" "<<s<<" "<<t<<" "<<qwq<<"^^^\n";
                    cnt++;
                    if(cnt>=10)return 1;
                    ans+=(check(i,j)<=r);
                    if(oy==0)j=0;
                    else if(j==t)j=0;
                    else if(j==qwq)j=t;
                    else if(j==s)j=qwq;
                }
                if(cnt1>=10)return 2;
                if(ox==0)i=0;
                else if(i==t)i=0;
                else if(i==qwq)i=t;
                else if(i==s)i=qwq;
            }
            cout<<ans<<"\n";
        }
    }else{
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            ljb[u].pb(v);
            ljb[v].pb(u);
        }
        cin>>m;
        while(m--){
            int s,t,ox,oy,r,ans=0;
            cin>>s>>t>>ox>>oy>>r;
            f(s,0);
            int qwq=1;
            for(int i=1;i<=n;i++){
                if(cmp(i,t))qwq++;
            }
            for(int i=1;i<=n;i++)ljb1[i].clear();
            if(qwq<=r)ans++;
            cout<<ans<<"\n";
        }
    }
    return 0;
}
