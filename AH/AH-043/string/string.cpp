#include<iostream>
#include<cstdio>
using namespace std;
int n,k,s[210],ans[210];
bool ok;
void check(int len){
    bool flag_s=false;
    int cnt=0;
    for(int l=1;l<=len;l++){
        for(int r=l;r<=len;r++){
            int pre_len=r-l+1;
            bool flag=false;
            for(int i=1;i<=min(n,pre_len);i++){
                if(ans[l+i-1]<s[i]){
                    cnt++;
                    flag=true;
                    break;
                }
                else if(ans[l+i-1]>s[i]){
                    flag=true;
                    break;
                }
            }
            if(flag==false){
                if(pre_len<n){
                    cnt++;
                }
                else if(pre_len==n){
                    flag_s=true;
                }
            }
        }
    }
    if(flag_s  &&  cnt==k){
        ok=true;
        for(int i=1;i<=len;i++){
            printf("%d",ans[i]);
        }
        printf("\n");
    }
}
void dfs(int cur,int lim){
    if(ok){
        return ;
    }
    if(cur>lim){
        check(lim);
        return ;
    }
    ans[cur]=0;
    dfs(cur+1,lim);
    ans[cur]=1;
    dfs(cur+1,lim);
}
void solve(){
    scanf("%d %d",&n,&k);
    for(int i=1;i<=n;i++){
        char ch;
        cin>>ch;
        s[i]=ch-'0';
    }
    ok=false;
    for(int len=1;len<=15;len++){
        dfs(1,len);
    }
    if(!ok){
        printf("Impossible\n");
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T;
    scanf("%d %d",&c,&T);
    while(T--){
        solve();
    }
    return 0;
}