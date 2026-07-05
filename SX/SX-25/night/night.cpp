#include<bits/stdc++.h>
using namespace std;
const int N=1000;
int c,T;
int n,m,l,r;
int a[N],b[N],pre[N];
int ans[N],cnt;
bool flag;
void dfs(){
    if(flag)return;
    if(r-l+1==m){
        bool res=1;
        for(int i=1;i<=m;i++){
            if(a[i+l-1]!=b[i]){
                res=0;
                break;
            }
        }
        if(res){
            flag=1;
            cout<<"Yes"<<endl;
            for(int i=1;i<=cnt;i++)cout<<ans[i]<<" ";
            cout<<endl;
        }
        return;
    }

    int tmp[N];
    for(int i=l;i<=r;i++)tmp[i]=a[i];

    a[r+1]=a[l]^a[l+1];
    l+=2;r++;
    ans[++cnt]=1;
    dfs();
    l-=2;r--;
    cnt--;
    for(int i=l;i<=r;i++)a[i]=tmp[i];

    a[l-1]=a[r]^a[r-1];
    l--;r-=2;
    ans[++cnt]=2;
    dfs();
    l++;r+=2;
    cnt--;
    for(int i=l;i<=r;i++)a[i]=tmp[i];
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    cin>>c>>T;
    if(c==3){
        while(T--){
            cin>>n>>m;
            int num=0;
            for(int i=1;i<=n;i++){
                cin>>a[i];
                num=num^a[i];
            }
            cin>>b[1];
            if(num==b[1]){
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-1;i++)cout<<1<<" ";
                cout<<endl;
            }else cout<<"No"<<endl;
        }
    }else{
        while(T--){
            cin>>n>>m;
            l=400,r=l+n-1;
            cnt=0;
            flag=0;
            for(int i=l;i<=r;i++)cin>>a[i];
            for(int i=1;i<=m;i++)cin>>b[i];
            dfs();
            if(!flag)cout<<"No"<<endl;
        }
    }

    return 0;
}