#include<bits/stdc++.h>
#define int long long
#define N 10005
#define mod 998244353
using namespace std;
int id,Tc=1,n,k,f[N],g[N],val[N];
string c;
bool flag;
bool cmp(string a,string b){
    for(int i=0;i<min(a.size(),b.size());i++){
        if(a[i]<b[i])return 1;
        if(a[i]>b[i])return 0;
    }
    return a.size()<b.size();
}
void dfs(int u){
    if(flag)return;
    if(u==16){
        flag=0;
        return;
    }
    for(int i=0;i<1<<u;i++){
        string s="";
        for(int j=0;j<u;j++){
            if(i>>j&1)s+='1';
            else s+='0';
        }
        int cnt=0;
        bool occ=0;
        for(int l=0;l<u;l++){
            string t="";
            for(int r=l;r<u;r++){
                t+=s[r];
                if(c==t){
                    occ=1;
                }
                if(cmp(t,c))cnt++;
            }
        }
        if(cnt==k&&occ){
            flag=1;
            cout<<s<<'\n';
            return;
        }
    }
    dfs(u+1);
}
void solve(int cs){
    if(!cs)return;
    cin>>n>>k>>c;
    if(id>=1&&id<=3){
        flag=0;
        dfs(n);
        if(!flag){
            cout<<"Impossible\n";
        }
        return;
    }
    else if(id>=4&&id<=6){
        int cur=n*(n+1)/2-1;
        if(cur>k){
            cout<<"Impossible\n";
            return;
        }
        memset(f,0x3f,sizeof f);
        memset(g,0,sizeof g);
        for(int i=n;;i++){
            int tmp=cur+(i-n)*(n-1);
            if(tmp>k)break;
            f[tmp]=i;
            g[tmp]=i;
        }
        for(int i=1;i<=10000;i++){
            if(i<n)val[i]=i*(i+1)/2;
            else if(i==n)val[i]=i*(i+1)/2-1;
            else val[i]=n*(n+1)/2-1+(i-n)*(n-1);
        }
        for(int i=1;i<=k;i++){
            for(int j=k;j;j--){
                for(int x=1;;x++){
                    if(val[x]+j>k)break;
                    if(f[j]+x+1<f[j+val[x]]){
                        f[j+val[x]]=f[j]+x+1;
                        g[j+val[x]]=x;
                    }
                }
            }
        }
        if(f[k]>1e9){
            cout<<"Impossible\n";
            return;
        }
        int now=k;
        while(now){
            for(int i=1;i<=g[now];i++){
                cout<<'0';
            }
            if(val[g[now]]!=now)cout<<'1';
            now-=val[g[now]];
        }
        cout<<'\n';
        return;
    }
    else if(id>=7&&id<=9){
        if(n*(n+1)/2-1>k){
            cout<<"Impossible\n";
            return;
        }
        int len=n;
        while(len*(len+1)/2<=k)len++;
        int t=len-n+1;
        int tmp=len*(len+1)/2-1;
        while(tmp>k){
            tmp--;
            t--;
        }
        for(int i=1;i<=len;i++){
            if(i>=t&&i<=t+n-1)cout<<'1';
            else cout<<'0';
        }
        cout<<'\n';
        return;
    }
    else{
        cout<<"Impossible\n";
        return;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    // init();
    cin>>id>>Tc;
    for(int cs=1;cs<=Tc;cs++){
        solve(cs);
    }
    // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
    return 0;
}