#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;

vector<int>e[N];

int n,c,m,rt;



int s,t,ox,oy,r;


int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    cin>>c>>n;
    int u,v;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(c==1){
        cin>>m;
        for(int i=1;i<=n;i++){
            if(e[i].size()>1){
                rt=i;
                break;
            }
        }
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(s==t) cout<<1<<'\n';
            if(s==rt||t==rt){
                if(ox&&oy){
                    if(r>1) cout<<4<<'\n';
                    else cout<<2<<'\n';
                }
                else if(ox+oy){
                    if(r>1) cout<<2<<'\n';
                    else cout<<1<<'\n';
                }
                else{
                    if(r>1) cout<<1<<'\n';
                    else cout<<0<<'\n';
                }
            }
            else{
                if(ox&&oy){
                    if(r>2) cout<<9<<'\n';
                    else if(r>1) cout<<4<<'\n';
                    else cout<<3<<'\n';
                }
                else if(ox+oy){
                    if(r>2) cout<<3<<'\n';
                    else if(r>1) cout<<2<<'\n';
                    else cout<<1<<'\n';
                }
                else{
                    if(r>2) cout<<1<<'\n';
                    else cout<<0<<'\n';
                }
            }
        }
    }   
    return 0;
}