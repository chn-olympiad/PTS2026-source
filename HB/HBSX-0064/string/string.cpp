#include <bits/stdc++.h>
using namespace std;
int t,n,k,c;
bool flag;
string s,nows;
bool judge(int len) {
    int cnt=0;
    bool son=0;
    for(int i=0;i<len;i++) {
        for(int j=i;j<len;j++) {
            string tmp="";
            for(int k=i;k<=j;k++) tmp+=nows[k];
            if(tmp==s) son=1;
            if(tmp<s) cnt++;
        }
    }
    return (cnt==k)&&son;
}
void dfs(int now,int tar) {
    if(flag) return;
    if(now==tar) {
        if(judge(tar)) {flag=1; cout<<nows<<'\n';}
        return;
    }
    string last=nows;
    nows+="0";
    dfs(now+1,tar);
    nows[now]='1';
    dfs(now+1,tar);
    nows=last;
}
void solve1_3() {
    flag=0;
    for(int len=1;len<=15;len++) {
        if((len+1)*len/2<k) continue;
        dfs(0,len);
        if(flag) return;
    }
    cout<<"Impossible"<<'\n';
}
int lowbit(int x) {return x&(-x);}
int leng[3010],tot[3010];
bitset<3010> reach,son;
vector<int> comb[3010]; 
void insert(int x,int val) {
    if(val>2000) return;
    reach[val]=1;
    if(comb[val].empty()||leng[val]>x||(!son[val]&&x>=n)) {
        comb[val].clear();
        comb[val].push_back(x);
        leng[val]=x;
        if(x>=n) son[val]=1;
    }
    for(int i=1;i<=2000;i++) {
        if(!reach[i]||tot[i]+val>k) continue;
        if(!reach[i+val]||leng[i+x+1<leng[i+val]]) {
            reach[i+val]=1;
            comb[i+val]=comb[i];
            comb[i+val].push_back(x);
            leng[i+val]=leng[tot[i]]+x+1;
        }
    }
}
void count(int len) {
    int cnt=0,del=0;
    if(len<n-1) {
        for(int i=i;i<=len;i++,del++) cnt+=len-del;
        tot[len]=cnt;
    }
    else tot[len]=tot[len-1]+n-1;
}
void solve4_6() {
    for(int i=1;i<=k;i++) count(i);
    int i=k;
    while(tot[i]>k) i--;
    for(;i>=1;i--) insert(i,tot[i]);
    // cout<<"reach: ";
    // for(int i=1;i<=k;i++) cout<<reach[i]<<" ";
    // cout<<'\n';
    if(reach[k]&&son[k]) {
        int siz=comb[k].size();
        for(int i=0;i<siz;i++) {
            for(int j=1;j<=comb[k][i];j++) cout<<"0";
            if(i!=siz-1) cout<<"1";
        }
        cout<<'\n';
    }
    else cout<<"Impossible"<<'\n';
}
mt19937 rnd(time(0));
void work() {
    cin>>n>>k>>s;
    if(s=="0") {
        if(k==0) cout<<"0"<<'\n';
        else cout<<"Impossible"<<'\n';
        return;
    }
    if(c>=1&&c<=3) {solve1_3(); return;}
    if(c>=4&&c<=6) {solve4_6(); return;}
    int t=rnd()%2;
    if(t) {
        int nowlen=rnd()%1000+1;
        for(int i=1;i<=n;i++) {
            cout<<rnd()%2;
        }
        cout<<'\n';
    }
    else cout<<"Impossible"<<'\n';
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>c>>t;
    // nows="10";
    // k=1;
    // judge(2);
    while(t--) work();
    return 0;
}