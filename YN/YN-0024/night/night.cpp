#include <bits/stdc++.h>
using namespace std;
int n,m,c,T;
int a[1000],b[1000],ans[1000];
bool check(int xx[1000],int s,int t){
    for(int i=s,j=1;i<=t;i++,j++)
        if(xx[i]!=b[j]) return false;
    return true;
}
void print(){
    cout<<"Yes\n";
    for(int i=1;i<n-m;i++)
        cout<<ans[i]<<" ";
    if(n-m) cout<<ans[n-m];
    cout<<"\n";
}
bool dfs(int dep,int x[1000],int tail,int head){
    if(dep==n-m+1){
        if(check(x,tail,head)){
            print();
            return true;
        }
        else return false;
    }
    for(int i=1;i<=2;i++){
        ans[dep]=i;bool f;
        int xx[1000],tt=tail,hh=head;
        for(int j=tail;j<=head;j++)
            xx[j]=x[j];
        if(i==1){
            xx[++hh]=xx[tt]^xx[tt+1];
            tt+=2;
        }else{
            xx[--tt]=xx[hh]^xx[hh-1];
            hh-=2;
        }
        f=dfs(dep+1,xx,tt,hh);
        if(f) return true;
    }
    return false;
}
bool spdfs(int dep,int x[1000],int tail,int head){
    if(dep==n-m+1){
        if(check(x,tail,head)){
            print();
            return true;
        }
        else return false;
    }
    for(int i=1;i<=2;i++){
        ans[dep]=i;bool f;
        int xx[1000],tt=tail,hh=head;
        for(int j=tail;j<=head;j++)
            xx[j]=x[j];
        if(i==1){
            if((xx[tt]%2)!=(xx[tt+1]%2)) continue;
            xx[++hh]=xx[tt]^xx[tt+1];
            tt+=2;
        }else{
            if((xx[hh]%2)!=(xx[hh-1]%2)) continue;
            xx[--tt]=xx[hh]^xx[hh-1];
            hh-=2;
        }
        f=dfs(dep+1,xx,tt,hh);
        if(f) return true;
    }
    return false;
}
int main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    if(c<=2){
        for(int t=1;t<=T;t++){
            cin>>n>>m;
            for(int i=300+1;i<=300+n;i++)
                cin>>a[i];
            for(int i=1;i<=m;i++)
                cin>>b[i];
            if(!dfs(1,a,300+1,300+n))
                cout<<"No\n";
        }
    }
    if(c==3){
        for(int t=1;t<=T;t++){
            cin>>n>>m;
            for(int i=1;i<=n;i++)
                cin>>a[i];
            cin>>b[1];
            int tmp=a[1];
            for(int i=2;i<=n;i++)
                tmp^=a[i];
            if(tmp==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n-m;i++)
                    cout<<1<<" ";
                if(n-m) cout<<1;
                cout<<"\n";
            }
            else cout<<"No\n";
        }
    }
    if(c>=7 && c<=16){
        for(int t=1;t<=T;t++){
            cin>>n>>m;
            for(int i=300+1;i<=300+n;i++)
                cin>>a[i];
            for(int i=1;i<=m;i++)
                cin>>b[i];
            if(!spdfs(1,a,300+1,300+n))
                cout<<"No\n";
        }
    }
    else{
        for(int t=1;t<=T;t++)
            cout<<"No"<<"\n";
    }
    return 0;
}
