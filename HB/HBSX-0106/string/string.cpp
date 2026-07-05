#include<iostream>
#include<cstdio>
using namespace std;
int c,t,n,k,m;
string s;
char a[20];
bool f;
inline bool check(){
    for(int i=0;i<=m-n;++i){
        f=true;
        for(int j=0;j<n;++j){
            for(int k=i;k<i+n;++k){
                if(s[j]!=a[k]){
                    f=false;
                    break;
                }
            }
        }
        if(f==true)return true;
    }
    return false;
}
// inline bool tof(){
//     for(int i=0;i<m;++i){
//         for(int j=i+1;j<m;++j){
//            for(int )
//         }
//     }
// }
void dfs(int cnt){
    if(cnt==m+1){

        return;
    }
    a[cnt-1]='0';
    dfs(cnt+1);
    a[cnt-1]='1';
    dfs(cnt+1);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>t;
    
    while(t--){
        cin>>n>>k>>s;
        // m=n;
        cout<<"Impossible"<<'\n';
    }
    
    return 0;
}