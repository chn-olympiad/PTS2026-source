#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,c,m,ox,oy,r,s,t,b[N],k;
int f(int root,int d){
    if(root==k){
        if(d==k){
            return 1;
        }else{
            if(2<=r){
                return 1;
            }
        }
    }else{
        if(d==root){
            return 1;
        }else if(d==k){
            if(2<=r){
                return 1;
            }
        }else{
            if(3<=r){
                return 1;
            }
        }
    }
    return 0;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        b[u]++;
        b[v]++;
        if(b[u]>1){
            k=u;
        }
    }
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        int cnt=0;
        if(ox==0&&oy==0){
            cnt+=f(s,t);
        }else if(ox==0&&oy==1){
            if(s==k||t==k){
                cnt+=f(s,s);
                cnt+=f(s,t);
            }else{
                cnt+=f(s,s);
                cnt+=f(s,t);
                cnt+=f(s,k);
            }
        }else if(ox==1&&oy==0){
            if(s==k||t==k){
                cnt+=f(s,t);
                cnt+=f(t,t);
            }else{
                cnt+=f(s,t);
                cnt+=f(t,t);
                cnt+=f(k,t);
            }
        }else if(ox==1&&oy==1){
            int p[3],q[3],P,Q;
            p[1]=q[1]=s;
            p[2]=q[2]=t;
            p[3]=q[3]=k;
            if(s==k||t==k){
                P=2,Q=2;
            }else{
                P=3,Q=3;
            }
            for(int i=1;i<=P;i++){
                for(int j=1;j<=Q;j++){
                    cnt+=f(p[i],q[j]);
                }
            }
        }
        cout<<cnt<<"\n";
    }
    return 0;
}
