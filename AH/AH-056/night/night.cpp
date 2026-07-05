#include<bits/stdc++.h>
using namespace std;
int op,T,n,m,a[251],b[251],c[251],flag,d[251];
bool check(){
    memcpy(d,a,sizeof(a));
    int l=n;
    for(int i=1;i<=n-m;i++){
        if(c[i]==1){
            int t=d[1]^d[2];
            for(int j=1;j<=l-2;j++){
                d[j]=d[j+2];
            }
            d[l-1]=t;
            l--;
        }else{
            int t=d[l-1]^d[l];
            for(int j=l;j>=3;j--){
                d[j]=d[j-2];
            }
            d[1]=t;
            l--;
        }
    }
    for(int i=1;i<=l;i++){
        if(d[l]!=b[l])return false;
    }
    return true;
}
void dfs(int x){
    if(flag)return ;
    if(x==n-m+1){
        if(check()){
            flag=1;
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<c[i]<<" ";
            cout<<endl;
        }
        return ;
    }
    c[x]=1;
    dfs(x+1);
    c[x]=2;
    dfs(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>op>>T;
	while(T--){
        memset(c,0,sizeof(c));
        cin>>n>>m;
        flag=0;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int i=1;i<=m;i++)cin>>b[i];
        if(op>=1&&op<=2){
            dfs(1);
            if(!flag)cout<<"No\n";
        }else if(op==3){
            int ans=0;
            for(int i=1;i<=n;i++)ans^=a[i];
            if(ans==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++)cout<<1<<" ";
                cout<<endl;
            }else cout<<"No\n";
        }else if(op>=4&&op<=6){
            if(m==1){
                int ans=0;
                for(int i=1;i<=n;i++)ans^=a[i];
                if(ans==b[1]){
                    cout<<"Yes\n";
                    for(int i=1;i<=n-m;i++)cout<<1<<" ";
                    cout<<endl;
                }else cout<<"No\n";
            }
        }
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
