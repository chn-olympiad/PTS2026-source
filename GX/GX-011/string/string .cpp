#include<bits/stdc++.h>
using namespace std;

int n,k;
string s,s2;
char ss[1010];
int fl;
void dfs(int now,int L){
    if(fl==1) return;
    if(now>L){
        s2.push_back('S');
        for(int i=1;i<=L;i++)  s2.push_back(ss[i]);
        int f=s2.find(s);
        if(f==-1){
            s2.clear();
            return;
        }
        // cout<<s2<<'\n';
        // cout<<f<<'\n';
        int cnt=0;
        for(int len=1;len<=L;len++){
            for(int l=1;l<=L-len+1;l++){
                // cout<<s2.substr(l,len)<<'\n';
                if(s>s2.substr(l,len)) cnt++;
            }
        }
        if(cnt==k){
            // cout<<s2<<'\n';
            for(int i=1;i<=L;i++) cout<<ss[i];
            fl=1;
        }
        s2.clear();
        return;
    }
    ss[now]='0';
    dfs(now+1,L);
    ss[now]='1';
    dfs(now+1,L);
}


int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c,T;
    cin>>c>>T;
    while(T--){
        s2.clear();
        fl=0;
        cin>>n>>k;
        cin>>s;
        if(n<=15){
            for(int i=n;i<=15;i++){
                dfs(1,i);
                if(fl==1) break;
            }
            if(!fl) cout<<"Impossible";
        }
        else{
            int sum=0;
            for(int i=1;i<=n;i++){
                sum+=s[i]-'0';
            }
            if(sum==0){
                if(n>k-1){
                    cout<<"Impossible";
                }
                else{
                    cout<<'1';
                    for(int i=1;i<k;i++) cout<<'0';
                }
            }
            else if(sum==n){
                c=1;
                int i=1;
                while(i<k){
                    c++;
                    i+=c;
                }
                if(i==k){
                    for(int j=1;j<=c+n;j++){
                        cout<<'1';
                    }
                }
                else cout<<"Impossible";
            }
        }
        cout<<'\n';
    }
    return 0;
}