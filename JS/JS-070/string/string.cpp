#include<bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,a,b) for(int i=(a);i<=(b);i++)
#define DF(i,a,b) for(int i=(a);i>=(b);i--)
inline void chkmin(int& a,int b){if(a>b)a=b;}
inline void chkmax(int& a,int b){if(a<b)a=b;}
typedef pair<int,int> PII;
const int N=1000010,INF=1e18;
int n,k,c,T;
string s,f,resf;
int ok=0;
vector<int>res;
void dfs(int u,int id){
    if(u>id){
        int cnt=0;bool flag=0;
        F(i,1,id)
            F(j,i,id)cnt+=f.substr(i-1,j-i+1)<s;
        F(i,1,id-(int)s.size()+1)flag|=f.substr(i-1,(int)s.size())==s;
        //cout<<"f = "<<f<<", cnt = "<<cnt<<", flag = "<<flag<<"\n";
        if(cnt==k&&flag)ok=1,resf=f;
        return;
    }
    f.push_back('0');
    dfs(u+1,id);
    f.pop_back();
    if(ok)return;
    f.push_back('1');
    dfs(u+1,id);
    f.pop_back();
    if(ok)return;
}
inline void solve_brute(){
    ok=0;
    F(i,1,15) {dfs(1,i);if(ok)return cout<<resf<<"\n",void();}
    cout<<"Impossible\n";
}
int from[N],chose[N];
inline void solve_B(){
    //cout << "into the function" << endl;
    if(k<n*(n-1)/2-1)return cout<<"Impossible\n",void();
    int lim=k;
    vector<PII> v;
    F(i,1,lim)v.push_back({i<(n-1)?i*(i+1)/2:(n-1)*i+(n-1)-(n-1)*((n-1)+1)/2,i+1});
    res.clear();
    memset(from,0x3f,sizeof from);
    from[0]=0;
    F(i,0,(int)v.size()-1){
        if(v[i].first>k)break;
        F(j,v[i].first,lim)
            if(from[j]>from[j-v[i].first]+v[i].second)
                from[j]=from[j-v[i].first]+v[i].second,chose[j]=i;
    }
    while(lim!=0) {
        res.push_back(v[chose[lim]].second-1);
        lim-=v[chose[lim]].first;
    }
    int cnt=0;
    while(res[0]--)cout<<"0",cnt++;
    F(i,1,(int)res.size()-1) {
        cout<<"1",cnt++;
        while(res[i]--)cout<<"0",cnt++;
    }
    //cout<<"cnt = "<<cnt<<endl;
    //assert(cnt<=341);
    cout<<"\n";
    //exit(0);
}
/*
inline bool check(int mid){
    int tot=mid*(mid+1)/2;
    int need=tot-k;
    if(need==0){
        res.push_back(mid);
        return 1;
    }
    int lim=k;
    vector<PII> v;
    F(i,n,lim)v.push_back({i<n?0:(i-n+1)*(i-n+2)/2,i+1});
    res.clear();
    //cout<<"checking "<<mid<<", v: ";for(auto i:v)cout<<i.first<<" "<<i.second<<"\n";cout<<"\n";
    memset(from,0x3f,sizeof from);
    from[0]=0;
    F(i,0,(int)v.size()-1){
        if(v[i].first>k)break;
        F(j,v[i].first,lim)
            if(from[j]>from[j-v[i].first]+v[i].second)
                from[j]=from[j-v[i].first]+v[i].second,chose[j]=i;
    }
    if(from[need]>=INF)return 0;
    while(lim!=0) {
        res.push_back(v[chose[lim]].second-1);
        lim-=v[chose[lim]].first;
    }
    return 1;
}
inline void solve_C(){
    //exit(0);
    int l=1,r=3*sqrt(k),res=INF;
    while(l<=r){
        int mid=l+r>>1;
        //cout << "check mid = " << mid << endl;
        if(check(mid))l=mid+1,res=mid;
        else r=mid-1;
    }
    if(res==INF)return cout<<"Impossible\n",void();
    check(res);
    int cnt=0;
    while(::res[0]--)cout<<"1",cnt++;
    F(i,1,(int)::res.size()-1) {
        cout<<"0",cnt++;
        while(::res[i]--)cout<<"1",cnt++;
    }
    //cout<<"cnt = "<<cnt<<endl;
    //assert(cnt<=341);
    cout<<"\n";
}*/
inline void solve(){
    cin>>n>>k>>s;
    if(c>=1&&c<=3)return solve_brute();
    solve_B();
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    //freopen("my.txt","w",stdout);
    cin>>c>>T;// c=1;
    while(T--)solve();
    return 0;
}
