#include<bits/stdc++.h>
#define int long long
#define N 200
using namespace std;
int c,t,n,k,s[N+5],len,a[N+5];
char u;
int read(){
    int f=1,g=0;
    char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while('0'<=ch&&ch<='9'){
        g=g*10+ch-'0';
        ch=getchar();
    }
    return f*g;
}
void print(int x){
    if(x<0){
        putchar('-');
        x*=-1;
    }
    if(x>9)print(x/10);
    putchar(x%10+'0');
    return;
}
bool dfs(int x){
    if(x>len){
        int cnt=0,flag=0;
        // cout<<"a:";
        // for(int i=1;i<=len;i++){
        //     cout<<a[i];
        // }
        // cout<<"\n";
        for(int i=1;i<=len;i++){
            // cout<<a[i];
            for(int j=i;j<=len;j++){
                // cout<<"a[j]="<<a[j]<<" s[j-i+1]="<<s[j-i+1]<<"\n";
                if(a[j]<s[j-i+1]){
                    cnt+=len-j+1;
                    break;
                }
                else if(a[j]>s[j-i+1])break;
                else{
                    if(j-i+1==n){
                        flag=1;
                        break;
                    }
                    cnt++;
                }
            }
            // if(cnt>k)return 0;
        }
        // cout<<"cnt="<<cnt<<"\n";
        return cnt==k&&flag;
    }
    a[x]=0;
    if(dfs(x+1))return 1;
    a[x]=1;
    if(dfs(x+1))return 1;
    return 0;
}
main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    c=read(),t=read();
    while(t--){
        n=read(),k=read();
        for(int i=1;i<=n;i++){
            cin>>u;
            s[i]=u-'0';
        }
        bool flag=0;
        for(len=n;len<=15;len++){
            if(dfs(1)){
                flag=1;
                for(int i=1;i<=len;i++)print(a[i]);
                putchar('\n');
                break;
            }
        }
        if(!flag)printf("Impossible\n");
    }
    return 0;
}