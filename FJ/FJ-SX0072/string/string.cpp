#include <bits/stdc++.h>

using namespace std;

const int MAXK=2e3+5;

string s,t;
int k,n,len;

bool check(){
    string tmp;
    bool tt=0;
    int cnt=0;
    for(int i=0;i<len;++i){
        tmp=t[i];
        cnt+=(tmp<s);
        if(tmp==s) tt=1;
        for(int j=i+1;j<len;++j){
            tmp+=t[j];
            cnt+=(tmp<s);
            if(tmp==s) tt=1;
        }
    }
    return cnt==k && tt;
}//

bool flag=0;
void dfs(int idx){
    if(flag) return ;
    if(idx>len){
        if(check()){
            cout<<t<<'\n';flag=1;
        }
        return ;
    }
    t[idx]='0';dfs(idx+1);
    t[idx]='1';dfs(idx+1);
}//

bool all(int x){
    for(int i=0;i<n;++i) if(s[i]-'0'!=x) return 0;
    return 1;
}

int f[MAXK],g[MAXK];
void prework(){
    f[1]=2;g[1]=1;
    for(int i=2;i<MAXK;++i){
        f[i]=0x3f3f3f3f;
        for(int j=1;j*(j+1)/2<=i;++j){
            if(f[i-j*(j+1)/2]+j+1<f[i]) f[i]=f[i-j*(j+1)/2]+j+1,g[i]=j;
        }
        //printf("%d\n",f[i]);
    }
}

void work(){
    scanf("%d%d",&n,&k);flag=0;
    len=n;
    cin>>s;
    if(all(0)){
        k-=n*(n+1)/2-1;
        printf("%d\n",k);
        if(k<0){
            printf("Impossible\n");
            return ;
        }
        cout<<s;
        while(k>=n-1){
            k-=n-1;
            printf("0");
        }if(!k){
            printf("\n");
            return ;
        }
        while(k){
            printf("1");
            for(int i=1;i<=g[k];++i) printf("0");
            k-=g[k]*(g[k]+1)/2;
        }
        printf("\n");return ;
    }
    for(;len<=15;++len)
        if(!flag){
            t="";for(int i=1;i<=len;++i) t+=" ";
            dfs(0);
        }
    if(!flag) printf("Impossible\n");
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);

    prework();
    int c;
    int T;scanf("%d%d",&c,&T);
    while(T--) work();
    return 0;
}
