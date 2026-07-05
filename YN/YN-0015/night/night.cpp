//author fkxr
#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define out cout 
#define in cin

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int Tid,T;in>>Tid>>T;
    if(Tid<=3){for(;T--;){
        int n,m;in>>n>>m;
        vector<int>a,b;
        for(int i=1;i<=n;i++){
            int x;in>>x;
            a.push_back(x);
        }
        for(int i=1;i<=m;i++){
            int x;in>>x;
            b.push_back(x);
        }
        if(m==1){
            int res=0;
            for(auto i:a)res^=i;
            if(res==b[0]){
                out<<"Yes\n";
                for(int i=1;i<n;i++)out<<1<<" ";
                out<<"\n";
            }else{
                out<<"No\n";
            }
        }if(m==n){
            if(a==b)out<<"Yes\n\n";
            else out<<"No\n";
        }else{
            int k=n-m;bool flag=0;
            for(int i=0;i<(1<<k);i++){
                deque<int>q;
                for(auto i:a)q.push_back(i);
                vector<int>res;
                for(int j=0;j<k;j++){
                    if(i&(1<<j)){
                        res.push_back(1);
                        int x=q.front();q.pop_front();
                        x^=q.front();q.pop_front();
                        q.push_back(x);
                    }else{
                        res.push_back(2);
                        int x=q.back();q.pop_back();
                        x^=q.back();q.pop_back();
                        q.push_front(x);
                    }
                }
                vector<int>f;
                for(;q.size();q.pop_front())
                    f.push_back(q.front());
                if(f==b){
                    out<<"Yes\n";
                    for(auto i:res)out<<i<<" ";
                    out<<"\n";
                    flag=1;
                    break;
                }
            }if(!flag)out<<"No\n";
        }
    }}else{
        for(;T--;){
            int n,m;in>>n>>m;
            vector<int>a,b;
            int xr=0;
            for(int i=1;i<=n;i++){
                int x;in>>x;
                xr^=x;
                a.push_back(x);
            }
            for(int i=1;i<=m;i++){
                int x;in>>x;
                xr^=x;
                b.push_back(x);
            }
            if(xr){
                out<<"No\n";
                continue;
            }
            int k=n-(n-m)*2;
            if(k>0){
                bool flag=0;
                for(int i=0;i+k-1<m;i++){
                    for(int l=0;l+k-1<n;l++){
                        bool ok=1;
                        for(int r=0;r<k;r++){
                            if(b[i+r]!=a[l+r]){
                                ok=0;
                                break;
                            }
                        }
                        flag|=ok;
                        if(ok)break;
                    }
                    if(flag)break;
                }
                if(!flag){
                    out<<"No\n";
                    continue;
                }
            }
            out<<"Yes\n";
            for(int i=0;i<n-m;i++)out<<"1 ";
            out<<"\n";
        }
    }
    return 0;
}