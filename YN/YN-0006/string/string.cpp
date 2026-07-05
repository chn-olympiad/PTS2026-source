//20260307 2026shengxuan string tyk
#include<bits/stdc++.h>
using namespace std;
const int N=20;
string s,ans;
int n,k,t[N];
bool flagans;
void dfs(int pos,int x){
    if(flagans)
        return ;
    if(pos==x+1){
        /*string tt="";
        for(int i=1;i<=x;i++)
            tt+=t[i]+'0';
        if(tt=="011100")
                cout<<"tt1\n";*/
        bool flag=false;
        int cnt=0;
        for(int i=1;i+n-1<=x;i++){
            bool flag2=true;
            for(int j=0;j<n;j++){
                if(t[j+i]+'0'!=s[j]){
                    /*if(i==2&&tt=="011100"){
                        cout<<j<<" "<<t[i+j]<<" "<<s[n-j-1]<<"\n";
                    }*/
                    flag2=false;
                    break;
                }
            }
            if(flag2){
                flag=true;
                break;
            }
        }
        if(flag){
            /*if(tt=="011100")
                cout<<"tt\n";*/
            for(int i=1;i<=x;i++){
                string tmp="";
                for(int j=i;j<=x;j++){
                    tmp+=t[j]+'0';
                    if(tmp<s)
                        cnt++;
                    if(cnt>k)
                        return ;
                }
            }
            if(cnt==k){
                flagans=true;
                for(int i=1;i<=x;i++)
                    ans+=t[i]+'0';
                return ;
            }
        }
        return ;
    }
    t[pos]=0;
    dfs(pos+1,x);
    t[pos]=1;
    dfs(pos+1,x);
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        ans="";
        for(int i=n;i<=15;i++){
            flagans=false;
            dfs(1,i);
            if(flagans)
                break;
        }
        if(flagans)
            cout<<ans<<"\n";
        else
            cout<<"Impossible\n";
    }
    return 0;
}
/*
6 2
4 9
0000
4 10
0000
out:
0000
000010
*/
