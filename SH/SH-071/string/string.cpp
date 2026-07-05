#include<bits/stdc++.h>
using namespace std;
const int N=259;
int C,T,n,k;
string s;
bool check(int m,int p){
    for(int i=0;i+n-1<m;i++){
        bool flag=1;
        for(int j=0;j<n;j++)if(s[j]-'0'!=bool(p&(1<<(i+j)))){
            flag=0;
            break;
        }
        if(flag) return 1;
    }
    return 0;
}
bool cmp(int l,int r,int p){
    for(int i=l;i<=r;i++){
        if(i-l>=n) return 0;
        int d1=bool(p&(1<<i)),d2=s[i-l]-'0';
        if(d1<d2) return 1;
        if(d1>d2) return 0;
    }
    return (r-l+1<n);
}
void solvebf(){
    cin>>n>>k>>s;
    for(int i=n;i<=15;i++){
        for(int p=0;p<(1<<i);p++){
            if(!check(i,p)) continue;
            int cnt=0;
            for(int i1=0;i1<i;i1++)for(int i2=i1;i2<i;i2++) cnt+=cmp(i1,i2,p);
            if(cnt==k){
                for(int j=0;j<i;j++) cout<<bool(p&(1<<j));
                puts("");
                return;
            }
        }
    }
    puts("Impossible");
}
vector<int> ans;
void solve0(){
    ans.clear();
    cin>>n>>k>>s;
    k-=(n*(n+1)/2-1);
    if(k<0){
        puts("Impossible");
        return;
    }
    int cur=n-1,len=n;
    while(k!=0){
        if(k>=cur){
            k-=cur;
            if(cur<n-1) cur++;
            len++;
        }
        else{
            ans.push_back(len);
            cur=1;k--;
            len=1;
        }
    }
    ans.push_back(len);
    for(int i=0;i<ans.size();i++){
        for(int j=0;j<ans[i];j++) cout<<0;
        if(i!=ans.size()-1) cout<<1;
    }
    puts("");
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--){
        if(C<=3) solvebf();
        else if(C<=6) solve0();
        else;
    }
    return 0;
}
