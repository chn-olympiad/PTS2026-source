#include <bits/stdc++.h>
using namespace std;
bool __st__;
#define endl '\n'
int n,m;
list<int> a,b,c;
bool __ed__;
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cerr<<abs(&__st__-&__ed__)/1024.0/1024.0<<endl;
    cin.tie(0)->sync_with_stdio(0);
    int _T,_;
    cin>>_>>_T;
    while(_T--){
        cin>>n>>m;
        a.clear(),b.clear();
        for(int i=1;i<=n;i++){
            int t;
            cin>>t;
            a.push_back(t);
        }
        for(int j=1;j<=m;j++){
            int t;
            cin>>t;
            b.push_back(t);
        }
        int ans=-1;
        for(int S=0;S<(1<<(n-m));S++){
            c.clear();
            for(auto y:a){
                c.push_back(y);
            }
            for(int i=0;i<n-m;i++){
                if(((S>>i)&1)==0){
                    int x=c.front();c.pop_front();
                    int y=c.front();c.pop_front();
                    c.push_back(x^y);
                }else{
                    int x=c.back();c.pop_back();
                    int y=c.back();c.pop_back();
                    c.push_front(x^y);
                }
            }
            bool f=0;
            for(auto i=b.begin(),j=c.begin();i!=b.end();i++,j++){
                if(*i!=*j){
                    f=1;
                    break;
                }
            }
            if(!f){
                ans=S;
                break;
            }
        }
        if(ans>=0){
            puts("Yes");
            for(int i=0;i<n-m;i++){
                if((ans>>i)&1){
                    putchar('2');
                }else{
                    putchar('1');
                }
                putchar(' ');
            }
            puts("");
        }else{
            puts("No");
        }
    }
    cerr<<clock()<<endl;
    return 0;
}