//20260307 2026shengxuan night tyk
#include<bits/stdc++.h>
using namespace std;
const int N=255,M=1e3;
int a[N],b[N],now[M],ans[N],n,m,book[N];
bool flagans;
void dfs(int x){
    if(flagans)
        return ;
    if(x>n-m){
        /*for(int i=1;i<=n-m;i++)
            cout<<book[i]<<" ";
        cout<<"\n";*/
        int head=300,tail=300+n-1;
        for(int i=1;i<=n;i++)
            now[i+299]=a[i];
        for(int i=1;i<=n-m;i++){
            if(book[i]==1){
                int tmp=(now[head]^now[head+1]);
                head+=2,tail++;
                now[tail]=tmp;
            }
            else{
                int tmp=(now[tail]^now[tail-1]);
                head--,tail-=2;
                now[head]=tmp;
            }
        }
        bool flag=true;
        for(int i=1;i<=m;i++){
            if(now[i-1+head]!=b[i]){
                flag=false;
                break;
            }
        }
        if(flag){
            for(int i=1;i<=n-m;i++)
                ans[i]=book[i];
            /*if(book[1]==1)
                cout<<"2\n";*/
            flagans=true;
        }
        return ;
    }
    book[x]=1;
    dfs(x+1);
    book[x]=2;
    dfs(x+1);
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        flagans=false;
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            cin>>a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i];
        if(n-m<=15)
            dfs(1);
        else if(c==3){
            for(int i=1;i<=n;i++){
                if(a[i]==b[1])
                    flagans=true;
            }
        }
        else if(n-m<=20)
            dfs(1);
        if(flagans){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<ans[i]<<" ";
        }
        else
            cout<<"No";
        cout<<"\n";
    }
    return 0;
}
/*
3 2
20 1
1 2 3 4 5 1 2 3 4 5 1 2 3 4 5 1 2 3 4 5
2
20 1
6 2 8 3 6 2 8 3 6 2 8 3 6 2 8 3 6 2 8 3
9
*/
