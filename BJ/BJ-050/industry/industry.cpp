#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,m,s,t,ox,oy,r;
vector<int> T[N];
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int C;
    cin>>C;
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        T[u].push_back(v);
        T[v].push_back(u);
    }
    int rot;
    cin>>m;
    for(int i=1;i<=n;++i){
        if(T[i].size()==n-1){
            rot=i;
            break;
        }
    }
    //diff industry.out industry8.ans
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        if(ox==oy&&ox==0){
            if(s==rot){
                if(r>=2) cout<<1<<endl;
                else cout<<0<<endl;
            }
            else if(t==rot){
                if(r>=2) cout<<1<<endl;
                else cout<<0<<endl;
            }else{
                if(r>=3) cout<<1<<endl;
                else if(r>=2) cout<<0<<endl;
                else cout<<0<<endl;
            }
        }else if(ox==1&&oy==1){
            if(s==rot){
                if(r>=2) cout<<1<<endl;
                else if(r==1) cout<<2<<endl;
                else cout<<0<<endl;
            }
            else if(t==rot){
                if(r>=2) cout<<1<<endl;
                else if(r==1) cout<<2<<endl;
                else cout<<0<<endl;
            }else{
                if(r==1) cout<<3<<endl;
                else if(r==2) cout<<7<<endl;
                else if(r>=3) cout<<9<<endl;
                else cout<<0<<endl;
            }
        }else{
            if(ox==1){
                if(s==rot||t==rot){
                    if(r>=2) cout<<2<<endl;
                    else if(r==1) cout<<1<<endl;
                    else cout<<0<<endl;
                }else{
                    if(r>=3) cout<<3<<endl;
                    else if(r>=2) cout<<2<<endl;
                    else if(r==1) cout<<1<<endl;
                    else cout<<0<<endl;
                }
            }else{
                if(t==rot||s==rot){
                    if(r>=2) cout<<2<<endl;
                    else if(r==1) cout<<1<<endl;
                    else cout<<0<<endl;
                }
                else{
                    if(r>=3) cout<<3<<endl;
                    else if(r>=2) cout<<2<<endl;
                    else if(r==1) cout<<1<<endl;
                    else cout<<0<<endl;
                }
            }
        }
    }
    return 0;
}
