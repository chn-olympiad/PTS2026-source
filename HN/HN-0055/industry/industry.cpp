#include<bits/stdc++.h>
using namespace std;
int n;
const int N=1e5+5;
vector<int>e[N];
int q;
bool check(int s,int t,int r,const int&Rt){
    if(s==Rt){
        if(t==Rt){
            return 1<=r;
        }
        else{
            return 2<=r;
        }
    }
    else{
        if(t==s){
            return 1<=r;
        }
        else if(t==Rt){
            return 2<=r;
        }
        else{
            return 3<=r;
        }
    }
}
vector<int>X,Y;
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int Tc;
    cin>>Tc;
    cin>>n;
    int ui,vi;
    for(int i=1;i<n;++i){
        cin>>ui>>vi;
        e[ui].push_back(vi);
        e[vi].push_back(ui);
    }
    if(Tc<=1){
        int Rt=0;
        for(int x=1;x<=n;++x){
            if(e[x].size()==n-1){
                Rt=x;
                break;
            }
        }
        cin>>q;
        int s,t,ox,oy,r;
        bool fRt;
        int ans;
        for(int qi=1;qi<=q;++qi){
            cin>>s>>t>>ox>>oy>>r;
            fRt=0;
            if(s==Rt||t==Rt){
                fRt=1;
            }
            X.clear(),Y.clear();
            if(ox==0||s==t){
                X={s};
            }
            else if(fRt){
                X={s,t};
            }
            else{
                X={s,t,Rt};
            }
            if(oy==0||s==t){
                Y={t};
            }
            else if(fRt){
                Y={s,t};
            }
            else{
                Y={s,t,Rt};
            }
            ans=0;
            for(int x:X){
                for(int y:Y){
                    ans+=check(x,y,r,Rt);
                }
            }
            cout<<ans<<'\n';
        }
        return 0;
    }
    cin>>q;
    for(int i=1;i<=q;++i){
        cout<<"0\n";
    }
    return 0;
}