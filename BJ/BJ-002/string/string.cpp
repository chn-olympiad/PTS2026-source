#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
char c[20];
int hv[20],fl,lim;
void dfs(int i){
    if(fl)return;
    if(i>lim){
        int cnt=0;
        for(int p=1;p<=lim;++p){
            for(int j=0;j<n;++j){
                if(p+j>lim){
                    cnt+=j;
                    break;
                }
                else if(c[p+j]>s[j]){
                    cnt+=j;
                    break;
                }
                else if(c[p+j]<s[j]){
                    cnt+=lim-p+1;
                    break;
                }
                else if(j==n-1)cnt+=n-1;
            }
        }
        if(cnt==k){
            for(int j=1;j<=lim;++j)cout<<c[j];
            cout<<"\n";
            fl=1;
        }
        return;
    }
    if(hv[i])dfs(i+1);
    else{
        c[i]='0';
        dfs(i+1);
        c[i]='1';
        dfs(i+1);
    }
}
inline void solve1(){
    for(int i=n;i<=16;++i){
        lim=i;
        if(i==16)cout<<"Impossible\n";
        for(int j=1;j+n-1<=i;++j){
            for(int z=0;z<n;++z)c[j+z]=s[z],hv[j+z]=1;
            fl=0;
            dfs(1);
            for(int z=0;z<n;++z)hv[j+z]=0;
            if(fl)break;
        }
        if(fl) break;
    }
}
/*inline void solve2(){

}*/
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        solve1();
        //else solve2();
    }
    return 0;
}
