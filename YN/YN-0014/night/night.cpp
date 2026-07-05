#include<bits/stdc++.h>
using namespace std;
const int N=1005;
bool flag;
int c,T,n,m,a[N],b[N],book[N],tail,head;
void dfs(int sum){
    if(sum==m){
        if(flag==0)return;
        for(int i=head;i<=tail;i++){
            if(a[i]!=b[i-head+1])return;
        }
        cout<<"Yes\n";
        flag=0;
        for(int i=1;i<=n-m;i++)cout<<book[i]<<" ";
        cout<<'\n';
        //cout<<head<<" "<<tail<<endl;
        //for(int i=head;i<=tail;i++)cout<<a[i]<<" ";
        //cout<<'\n';
        return;
    }
    book[n-sum+1]=1;
    int tmp1=a[head],tmp2=a[head+1];
    a[++tail]=a[head]^a[head+1];
    a[head]=a[head+1]=-1;
    head+=2;
    //cout<<tmp1<<" "<<tmp2<<endl;
    //cout<<head<<" "<<tail<<endl;
    dfs(sum-1);
    book[n-sum+1]=2;
    head-=2;
    a[head]=tmp1;
    a[head+1]=tmp2;
    --tail;
    a[tail+1]=-1;
    tmp1=a[tail],tmp2=a[tail-1];
    a[--head]=a[tail]^a[tail-1];
    a[tail]=a[tail-1]=-1;
    tail-=2;
    //cout<<tmp1<<" "<<tmp2<<endl;
    //cout<<head<<" "<<tail<<endl;
    dfs(sum-1);
    ++head;
    tail+=2;
    a[head-1]=-1;
    a[tail]=tmp1;
    a[tail-1]=tmp2;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n>>m;
        flag=1;
        //cout<<n<<" "<<m<<endl;
        memset(a,0,sizeof(a));
        memset(b,0,sizeof(b));
        for(int i=n+1;i<=2*n;i++)cin>>a[i];
        //cout<<111<<endl;
        for(int j=1;j<=m;j++)cin>>b[j];
        //cout<<222<<endl;
        head=n+1,tail=2*n;
        dfs(n);
        if(flag){
            cout<<"No\n";
        }
    }
    return 0;
}
