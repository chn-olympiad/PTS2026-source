#include<bits/stdc++.h>
using namespace std;
const int N=502;
int a[N],b[N];
deque<int> v;
bool check(int l){
    for(int i=1;i<=l;i++){
        if(v.front()!=b[i]) return 0;
        v.pop_front();
    }
    return 1;
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T;
    cin>>c>>T;
    while(T--){
        int n,m,p=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            p^=a[i];
        }
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c<=2){
            bool fl=0;
            for(int s=0;s<(1<<(n-m));s++){
                while(!v.empty()) v.pop_front();
                for(int i=1;i<=n;i++) v.push_back(a[i]);
                for(int i=0;i<n-m;i++){
                    int x,y;
                    if((s>>i)&1){
                        x=v.back(),v.pop_back();
                        y=v.back(),v.pop_back();
                        v.push_front(x^y);
                    }
                    else{
                        x=v.front(),v.pop_front();
                        y=v.front(),v.pop_front();
                        v.push_back(x^y);
                    }
                }
                if(!check(m)) continue;
                cout<<"Yes"<<'\n';
                for(int i=0;i<n-m;i++) cout<<((s>>i)&1)+1<<' ';
                cout<<'\n';fl=1;break;
            }
            if(!fl) cout<<"No"<<'\n';
        }
        else if(c==3){
            if(p!=b[1]) cout<<"No"<<'\n';
            else{
                cout<<"Yes"<<'\n';
                for(int i=1;i<n;i++) cout<<1<<' ';
                cout<<'\n';
            }
        }
    }
    return 0;
}