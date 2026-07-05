#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<int,int> pii;
typedef pair<ll,int> pli;
typedef double dou;
const int N=1e6+10;
const ll mod=998244353;
#define ul u<<1
#define ur u<<1|1
ll read(){
    ll x=0,f=1;
    char ch=getchar();
    while(ch>'9'||ch<'0'){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}
int n,k;
string s;
bool cmp2(string t){
    for(int i=0;i<min(s.size(),t.size());i++) 
    if(t[i]<s[i]) return 1;
    else if(s[i]<t[i]) return 0;
    if(t.size()>=s.size()) return 0;
    //else if(t.size()==s.size()&&t[t.size()-1]==s[s.size()-1]) return 0;
    return 1;
}
bool cmp(string t){
    //cout<<"t:"<<t<<"\n";
    int sum=0;
    for(int len=1;len<=t.size();len++)
    for(int l=0;l+len-1<t.size();l++){
        //if(l==0&&len==t.size()) continue;
        //string bxh=t.substr(l,len);
        
        if(cmp2(t.substr(l,len))) sum++;
        //cout<<"sum:"<<sum<<" "<<bxh<<"\n";
        if(sum>k) return 0;
    }
    for(int l=0;l+s.size()-1<t.size();l++) if(s==t.substr(l,s.size())) return sum==k;
    //cout<<t<<" "<<"sum:"<<sum<<"\n";
    return 0;
}
string tmp;
bool f;
char cp[16];
void dfs(int u,int lim){
    if(f) return ;
    if(u==lim){
        tmp.clear();
        for(int i=0;i<lim;i++) tmp+=cp[i];
        //cout<<tmp<<"\n";
        if(cmp(tmp)) f=1;
        return ;
    }
    //tmp=tmp+'0';
    cp[u]='0';
    dfs(u+1,lim);
    if(f) return ;
    //tmp[u]='1';
    cp[u]='1';
    dfs(u+1,lim);
}
void solve1(){
    n=read();k=read();
    cin>>s;
    f=0;
    for(int i=s.size();i<=15;i++){
        dfs(0,i);
        if(f||i>s.size()+2) break;
    }
    if(f) cout<<tmp<<"\n";
    else printf("Impossible\n");
    tmp.clear();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    c=read();T=read();
    while(T--){
        solve1();
    }
    return 0;
}