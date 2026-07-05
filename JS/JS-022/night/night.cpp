#include<bits/stdc++.h>
#define pii pair<long long,long long>
#define mp make_pair
#define pb push_back
using namespace std;
int c,t;
int n,m,a[255],b[255],ans=0,qz[255];
bool u[2][255][255][255];
int fr[2][255][255][255];
inline void upd(bool b,int j,int k,int l,int op){
    u[b][j][k][l]=1;
    fr[b][j][k][l]=op;
}
vector<int>ans1;
void f(bool b,int j,int k,int l){
    if(!fr[b][j][k][l])return;
    if(fr[b][j][k][l]==-1){
        if(j==0)f(!b,k,l,0);
        else f(!b,0,j,k);
    }else{
        ans1.pb(fr[b][j][k][l]);
        if(fr[b][j][k][l]==1){
            f(b,j-2,k,l+1);
        }else{
            f(b,j+1,k,l-2);
        }
    }
}
bool can;
stack<int>rrr;
void f1(vector<int>v){
    if(v.size()==m){
        bool res=1;
        for(int i=0;i<m;i++){
            if(v[i]!=b[i+1]){
                res=0;
                break;
            }
        }
        if(res)can=1;
        return;
    }
    rrr.push(1);
    vector<int>qwq;
    for(int i=2;i<v.size();i++)qwq.pb(v[i]);
    qwq.pb(v[0]^v[1]);
    f1(qwq);
    if(can)return;
    rrr.pop();
    rrr.push(2);
    qwq.clear();
    qwq.pb(v[v.size()-1]^v[v.size()-2]);
    for(int i=0;i<v.size()-2;i++)qwq.pb(v[i]);
    f1(qwq);
    if(can)return;
    rrr.pop();
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    u[0][0][1][1]=u[1][1][1][0]=1;
    for(int i=2;i<=250;i++){
        for(int b=0;b<=1;b++){
            for(int j=0;j<=i;j++){
                for(int k=0;j+k<=i;k++){
                    int l=i-j-k;
                    if(!u[b][j][k][l])continue;
                    if(j){
                        upd(b,j-1,k,l+2,2);
                    }else{
                        if(fr[b][j][k][l]!=-1)upd(!b,k,l,0,-1);
                    }
                    if(l){
                        upd(b,j+2,k,l-1,1);
                    }else{
                        if(fr[b][j][k][l]!=-1)upd(!b,0,j,k,-1);
                    }
                }
            }
        }
        int b=0;
        for(int j=0;j<=i;j++){
            for(int k=0;j+k<=i;k++){
                int l=i-j-k;
                if(!u[b][j][k][l])continue;
                //cout<<b<<" "<<j<<" "<<k<<" "<<l<<"???\n";
                if(j){
                    upd(b,j-1,k,l+2,2);
                }else{
                    if(fr[b][j][k][l]!=-1)upd(!b,k,l,0,0);
                }
                if(l){
                    upd(b,j+2,k,l-1,1);
                }else{
                    if(fr[b][j][k][l]!=-1)upd(!b,0,j,k,0);
                }
            }
        }
    }
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        qz[0]=0;
        for(int i=1;i<=n;i++){
            cin>>a[i];
            qz[i]=qz[i-1]^a[i];
        }
        int qwq=0;
        for(int i=1;i<=m;i++){
            cin>>b[i];
            qwq^=b[i];
        }
        if(qwq!=qz[n]){
            cout<<"No\n";
            continue;
        }
        if(n==m){
            bool sm=1;
            for(int i=1;i<=n;i++)if(a[i]!=b[i])sm=0;
            if(sm){
                cout<<"Yes\n\n";
            }else{
                cout<<"No\n";
            }
            continue;
        }
        ans=0;
        if(c==1||c==2){
            while(!rrr.empty())rrr.pop();
            can=0;
            vector<int>qwq;
            for(int i=1;i<=n;i++)qwq.pb(a[i]);
            f1(qwq);
            ans1.clear();
            if(can){
                while(!rrr.empty())ans1.pb(rrr.top()),rrr.pop();
                reverse(ans1.begin(),ans1.end());
            }
            if(ans1.size()){
                cout<<"Yes\n";
                for(int i=0;i<ans1.size();i++){
                    cout<<ans1[i];
                    if(i+1!=ans1.size())cout<<" ";
                }
                cout<<"\n";
            }else{
                cout<<"No\n";
            }
            continue;
        }
        if(m==1){
            int qwq=0;
            for(int i=1;i<=n;i++){
                qwq^=a[i];
            }
            if(b[1]!=qwq){
                cout<<"No\n";
            }else{
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    cout<<"1";
                    if(i!=n-m)cout<<" ";
                }
                cout<<"\n";
            }
            continue;
        }
        if(m==2){
            ans1.clear();
            for(int l=1;l<=n&&!ans1.size();l++){
                for(int r=l;r<=n;r++){
                    if(u[0][l-1][r-l+1][n-r]){
                        if((qz[l-1]^qz[r])==b[1]){
                            f(0,l-1,r-l+1,n-r);
                            break;
                        }
                    }
                    if(u[1][l-1][r-l+1][n-r]){
                        if((qz[r]^qz[l-1])==b[2]){
                            f(1,l-1,r-l+1,n-r);
                            break;
                        }
                    }
                }
            }
            if(ans1.size()){
                cout<<"Yes\n";
                for(int i=0;i<ans1.size();i++){
                    cout<<ans1[i];
                    if(i+1!=ans1.size())cout<<" ";
                }
                cout<<"\n";
            }else{
                cout<<"No\n";
            }
            continue;
        }
        if(7<=c&&c<=11){
            /*
            ans1.clear();
            deque<int>qwq;
            for(int i=1;i<=n;i++)qwq.push_back(a[i]);
            while(qwq.size()>m){
                if(qwq.front()&1){
                    ans1.pb(2);
                    int v1=qwq.back();
                    qwq.pop_back();
                    int v2=qwq.back();

                }
            }*/
        }
    }
    return 0;
}
