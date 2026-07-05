#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+5;
int n,k;
string s;
int find(string s,string t){
    for(int i=0;i+s.size()<=t.size();++i){
        if(t.substr(i,s.size())==s)
            return 1;
    }
    return 0;
}
void work(){
    cin>>n>>k>>s;
    for(int len=1;len<=15;++len){
        for(int sta=0;sta<(1<<15);++sta){
            int cnt=0;
            string t;
            for(int i=0;i<len;++i){
                t+=(sta>>i&1)+'0';
            }
            if(!find(s,t))continue;
            for(int i=0;i<len;++i){
                for(int j=i;j<len;++j){
                    cnt+=(s>t.substr(i,j-i+1));
                }
            }
            if(k==cnt){
                cout<<t<<'\n';
                return;
            }
            // cout<<cnt<<' ';
        }
    }
    cout<<"Impossible\n";
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        work();
    }
    return 0;
}