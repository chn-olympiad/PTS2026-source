#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
void init(int c,int t){
    return;
}
int n,m,k;
mt19937 mt(time(0));
class SOL_wh{
public:
    int e[N];
    void sol(vector<int>& u,vector<int>& v){
        vector<vector<int>> ope;
        memset(e,0,sizeof(e));
        for(int i=0;i<m;++i){
            int x=u[i]-1,y=v[i]-1;
            e[x]|=(1<<y);
            e[y]|=(1<<x);
        }
        vector<int> dz,zz;
        for(int i=0;i<(1<<n);++i){
            if(__builtin_popcount(i)==k)dz.push_back(i);
            if(__builtin_popcount(i)==k-1)zz.push_back(i);
        }
        while(true){
            bool fl=0;
            shuffle(dz.begin(),dz.end(),mt);
            for(int i:dz){
                int cn=0;
                for(int j=0;j<n;++j){
                    if(!(i&(1<<j)))continue;
                    cn+=(k-1)-2*__builtin_popcount(e[j]&i);
                }
                if(cn<=0)continue;
                fl=1;
                vector<int> np;
                for(int j=0;j<n;++j){
                    if(!(i&(1<<j)))continue;
                    e[j]^=i-(1<<j);
                    np.push_back(j+1);
                }
                ope.push_back(np);
                break;
            }
            if(!fl){
                for(int z:zz){
                    int x=-1,y=-1;
                    int mx=-n,my=-n;
                    for(int i=0;i<n;++i){
                        if(z&(1<<i))continue;
                        int mi=(k-1)-2*__builtin_popcount(e[i]&z);
                        if(mi>mx){
                            y=x,my=mx;
                            x=i,mx=mi;
                        }
                        else if(mi>my){
                            y=i,my=mi;
                        }
                    }
                    if(mx+my>0){
                        e[x]^=z;e[y]^=z;
                        vector<int> nd;
                        for(int i=0;i<n;++i){
                            if(z&(1<<i)){
                                nd.push_back(i+1);
                                e[i]^=(1<<x)|(1<<y);
                            }
                        }
                        nd.push_back(x+1);ope.push_back(nd);
                        nd.back()=y+1;ope.push_back(nd);
                        fl=1;
                    }
                }
                if(fl)continue;
                break;
            }
        }
        int cn=0;
        for(int i=0;i<n;++i)cn+=__builtin_popcount(e[i]);
        report(cn/2);
        for(vector<int>& nv:ope)invert(nv);
    }
}sol_wh;
int e[N][N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    ::n=n;::m=m;::k=k;
    if(k<4){
        memset(e,0,sizeof(e));
        for(int i=0;i<m;++i){
            int x=u[i]-1,y=v[i]-1;
            e[x][y]=e[y][x]=1;
        }
        if(k==2){
            report(n*(n-1)/2);
            for(int i=0;i<n;++i){
                for(int j=0;j<i;++j){
                    if(e[i][j])continue;
                    invert({i+1,j+1});
                }
            }
            return;
        }
        vector<int> d(n);
        for(int i=0;i<n;++i){
            for(int j=0;j<n;++j){
                if(e[i][j])++d[i];
            }
        }
        vector<vector<int>> ope;
        set<pair<int,int>> st;
        for(int i=0;i<n;++i){
            st.emplace(d[i],i);
        }
        while(!st.empty()){
            auto [nd,no]=*st.begin();
            if(nd+2>n-1)break;
            int x=-1,y=-1;
            for(int i=0;i<n;++i){
                if(i==no)continue;
                if(e[no][i])continue;
                if(x==-1)x=i;
                else{
                    y=i;
                    break;
                }
            }
            ope.push_back({no+1,x+1,y+1});
            st.erase({d[no],no});st.erase({d[x],x});st.erase({d[y],y});
            d[no]+=2;d[x]++;d[y]++;
            e[no][x]=e[x][no]=e[no][y]=e[y][no]=1;
            if(e[x][y]){
                d[x]--;d[y]--;e[x][y]=e[y][x]=0;
            }
            else{
                d[x]++;d[y]++;e[x][y]=e[y][x]=1;
            }
            st.emplace(d[no],no);st.emplace(d[x],x);st.emplace(d[y],y);
        }
        int cn=0;
        for(int i=0;i<n;++i){
            for(int j=0;j<i;++j)cn+=e[i][j];
        }
        report(cn);
        for(auto& nv:ope)invert(nv);
        return;
    }
    sol_wh.sol(u,v);
}
