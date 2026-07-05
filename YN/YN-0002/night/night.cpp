#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=305;
int a[N],b[N],op[N],n,m,flag;
int q[N*10],tl,hd;
bool check(){
    tl=500,hd=500+n-1;
    for(int i=500;i<500+n;i++) q[i]=a[i-499];
    for(int i=1;i<=n-m;i++){
        if(op[i]==2) q[--tl]=q[hd]^q[hd-1],hd-=2;
        else q[++hd]=q[tl]^q[tl+1],tl+=2;
    }
    for(int i=tl;i<=hd;i++){
        if(b[i-tl+1]!=q[i]) return 0;
    }
    cout<<"Yes\n";
    for(int i=1;i<=n-m;i++) cout<<op[i]<<" ";cout<<"\n";
    return 1;
}
void dfs(int x){
    if(flag) return;
    if(x>n-m){
        if(check()) flag=1;
        return;
    }
    op[x]=1;dfs(x+1);
    op[x]=2;dfs(x+1);
}
int check(int l,int r){
    int p=0;
    if(l==0||l==1) swap(l,r),p++;
    while(l+r>1){
        if(l==1&&r==1) return -1;
        l=l+r/2,r=r%2;p++;swap(l,r);
    }
    if(p%2) swap(l,r);
    return (l==0?0:1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int id,t;
    cin>>id>>t;
    while(t--){
        int sum1=0,sum2=0;flag=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i],sum1=sum1^a[i];
        for(int i=1;i<=m;i++) cin>>b[i],sum2=sum2^b[i];
        if(sum1!=sum2){
            cout<<"No\n";
            continue;
        }
        if(id==3){
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<1<<" ";cout<<"\n";
            continue;
        }
        else if(id==1||id==2){
            dfs(1);
            if(flag==0) cout<<"No\n";
        }else{
            int ssum;flag=0;
            for(int i=1;i<=n;i++){
                ssum=0;
                for(int j=i;j<=n;j++){
                    ssum=ssum^a[j];
                    if(ssum==b[1]){
                        //cout<<i<<" "<<j<<"\n";
                        int w=check(i-1,n-j);
                        int l=j-i+1,r=0;
                        if(w>=0){
                            if(w==0) swap(l,r);
                            if(check(l,r)==0){
                                cout<<"Yes\n",flag=1;
                                for(int i=1;i<=n-m;i++) cout<<1<<" ";cout<<"\n";
                            }
                        }
                    }else if(ssum==b[2]){
                        //cout<<i<<" "<<j<<"\n";
                        int w=check(i-1,n-j);
                        int l=j-i+1,r=0;
                        if(w>=0){
                            if(w==0) swap(l,r);
                            if(check(l,r)==1){
                                cout<<"Yes\n",flag=1;
                                for(int i=1;i<=n-m;i++) cout<<1<<" ";cout<<"\n";
                            }
                        }
                    }
                    if(flag) break;
                }
                if(flag) break;
            }
            if(!flag) cout<<"No\n";
        }
    }
    return 0;
}
