#include<bits/stdc++.h>
#include<string>
using namespace std;
const int N=205;
int c,t,n,k,a[20],m,ansp;
string s,ans;
void dfs(int step){
    if(step==m+1){
        string t="";
        for(int i=1;i<=m;i++){
            if(a[i]==0)t=t+"0";
            else t=t+"1";
        }
        int f=0;
        for(int i=0;i<=m-n;i++){
            if(t.substr(i,n)==s){
                f=1;
                break;
            }
        }
        if(f==0)return;
        int cnt=0;
        for(int i=0;i<m;i++){
            for(int j=1;i+j<=m;j++){
                if(t.substr(i,j)<s)cnt++;
                if(cnt>k)break;
            }
        }
        if(cnt==k){
            if(ansp==0)ansp=m,ans=t;
        }
        return;
    }
    a[step]=0;
    dfs(step+1);
    a[step]=1;
    dfs(step+1);
}
int get(int m){
    if(m>=n)return (m-(n-2))*(n-1)+(n-1)*(n-2)/2;
    return m*(m+1)/2;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    if(1<=c&&c<=3){
        while(t--){
            scanf("%d%d",&n,&k);
            cin>>s;
            ansp=0;
            for(int i=n;i<=15;i++){
                m=i,dfs(1);
                if(ansp)break;
            }
            if(ansp)cout<<ans<<endl;
            else puts("Impossible");
        }
    }
    if(4<=c&&c<=6){
        while(t--){
            scanf("%d%d",&n,&k);
            cin>>s;
            if(n*n-1>k){
                puts("Impossible");
                continue;
            }
            else{
                string ans1="";
                int f=0,p=0;
                for(int i=k;i>=1;i--){
                    if(f==0&&get(i)<=k)f=1,p=i-1;
                    while(get(i)<=k){
                        for(int j=1;j<=i;j++)cout<<"0";
                        k-=get(i);
                        if(k>0)cout<<"1";
                    }
                }
            }
            puts("");
        }
    }
    return 0;
}
