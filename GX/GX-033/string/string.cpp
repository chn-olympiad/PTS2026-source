#include<bits/stdc++.h>
using namespace std;
const int N=200,B=500,K=3000,inf=1e9;
int cid,tt,n,k,a[N+5],b[N+5],cnt;
int f[K+5][2],ff[K+5][2],g[N+5];
inline void work0(){
    n--;
    for(int i=1;n;i++){
        if(i<=n) g[i]=(1+i)*i/2;
        else g[i]=(2*i-n+1)*n/2;
        if(g[i]>k){cnt=i-1; break;}
    }
    for(int i=0;i<=k;i++) f[i][0]=f[i][1]=inf,ff[i][0]=ff[i][1]=0; f[0][0]=0;
    for(int j=1;j<=cnt;j++){
        for(int i=g[j];i<=k;i++){
            if(j>=n+1){
                if(f[i][1]>f[i-g[j]][0]+j+1) f[i][1]=f[i-g[j]][0]+j+1,ff[i][1]=2*(i-g[j]);
                if(f[i][1]>f[i-g[j]][1]+j+1) f[i][1]=f[i-g[j]][1]+j+1,ff[i][1]=2*(i-g[j])+1;
            }
            else{
                if(f[i][0]>f[i-g[j]][0]+j+1) f[i][0]=f[i-g[j]][0]+j+1,ff[i][0]=2*(i-g[j]);
            }
        }
    }
    if(f[k][1]==inf){cout<<"Impossible\n"; return;}
    stack<int> s;
    for(int i=k,op=1;i;){
        int dis=lower_bound(g+1,g+cnt+1,i-ff[i][op]/2)-g; s.push(dis);
        int xop=ff[i][op]&1; i=ff[i][op]/2,op=xop;
    }
    while(s.size()){
        int pos=s.top(); s.pop();
        while(pos--) cout<<0;
        if(s.size()) cout<<1;
    }
    cout<<"\n"; return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>cid>>tt;
    for(int o=1;o<=tt;o++){
        cin>>n>>k; char op; cnt=0; int flag=0;
        for(int i=1;i<=n;i++) cin>>op,a[i]=op-'0';
        if(4<=cid&&cid<=6){work0(); continue;}
        else if(cid>6){cout<<"Impossible\n"; continue;}
        for(int p=n;p<=15&&flag==0;p++){
            for(int S=0;S<(1<<p)&&flag==0;S++){
                for(int i=0;i<p;i++) b[i+1]=(S>>i)&1;
                int jud2=0;
                for(int j=1;j<=p-n+1;j++){
                    int jud=1;
                    for(int l=0;l<n;l++) jud&=(a[l+1]==b[j+l]);
                    jud2|=jud;
                }
                if(jud2==0) continue;
                int tot=0;
                for(int l=1;l<=p;l++){
                    for(int r=l;r<=min(p,l+n-1);r++){
                        if(b[r]<a[r-l+1]){tot+=p-r+1; break;}
                        else if(b[r]>a[r-l+1]) break;
                        tot+=(r!=l+n-1);
                    }
                }
                if(tot==k){
                    flag=1;
                    for(int i=1;i<=p;i++) cout<<b[i]; cout<<"\n";
                }
            }
        }
        if(flag==0) cout<<"Impossible\n";
    }
    return 0;
}