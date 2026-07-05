 #include <bits/stdc++.h>
 using namespace std;
 int c,T,n,m,a[1005],b[1005],ans[1005],g[1005],s,t,flag;
 void check(){
     for(int i=1;i<=m;i++){
        if(a[s+i-1]!=b[i]) return;
     }
     for(int i=1;i<=n-m;i++) g[i]=ans[i];
     flag=1;
 }
 void dg(int dep){
     if(flag) return;
     if(dep>n-m){
        check();
        return;
     }
     ans[dep]=1;
     int t1=a[s],t2=a[s+1];
     s+=2;t+=1;a[t]=t1^t2;
     dg(dep+1);
     s-=2;t-=1;a[s]=t1;a[s+1]=t2;
     ans[dep]=2;
     t1=a[t];t2=a[t-1];
     s-=1;t-=2;a[s]=t1^t2;
     dg(dep+1);
     s+=1;t+=2;a[t]=t1;a[t-1]=t2;
 }
 int main(){
    ios_base::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        if(c<=2){
            s=n+1;t=2*n;
            for(int i=1;i<=n;i++) a[n+i]=a[i];
            flag=0;
            dg(1);
            if(flag==0) cout<<"No"<<"\n";
            else{
                cout<<"Yes"<<"\n";
                for(int i=1;i<=n-m;i++) cout<<g[i]<<" ";
                cout<<"\n";
            }
        }
        else{
            int sum=0;
            for(int i=1;i<=n;i++) sum^=a[i];
            if(sum==b[1]){
                cout<<"Yes"<<"\n";
                for(int i=1;i<=n-m;i++) cout<<1<<" ";
                cout<<"\n";
            }
            else cout<<"No"<<"\n";
        }
    }
    return 0;
 }
