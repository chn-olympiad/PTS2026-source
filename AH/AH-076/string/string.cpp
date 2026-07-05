#include<bits/stdc++.h>
using namespace std;
int C,T;
int n,k,ok,up;
string s,r;
void dfs(int t){
    t=r.size();
    if(ok)return ;
    if(t>up){
        int cnt=0,x=0;
        for(int i=0;i<t;i++){
            for(int j=1;i+j-1<t;j++){
                if(r.substr(i,j)<s)cnt++;
                if(r.substr(i,j)==s)x=1;
            }
        }
        if(x&&cnt==k){
            cout<<r<<endl;
            ok=1;
        }
        return ;
    }
    r+="1";
    dfs(t+1);
    r.erase(r.size()-1,1);
    r+="0";
    dfs(t+1);
    r.erase(r.size()-1,1);
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>C>>T;
    while(T--){
        ok=0;
        cin>>n>>k>>s;
        if(C<=3){
            for(int i=n;i<=15;i++){
                r="";
                up=i;
                dfs(1);
                if(ok)break;
            }
            if(!ok)cout<<"Impossible"<<endl;
        }else if(C<=6){
            int tmp=n;
            if((tmp*2-n+2)*(n-1)/2>=k){
                if((tmp*2-n+2)*(n-1)/2==k)cout<<s<<endl;
                else cout<<"Impossible"<<endl;
                continue;
            }
            while(++tmp){
                if((tmp*2-n+2)*(n-1)/2>=k)break;
            }

        }
    }
    return 0;
}
