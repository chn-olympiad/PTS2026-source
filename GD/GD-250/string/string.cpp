#include<bits/stdc++.h>
using namespace std;
int flag,C,n,k,a[205],lim;
string s,t;
vector<string> f;
void check(){
    if(flag) return;
    t.clear();
    for(int i=1;i<=lim;i++) t+=a[i]+'0';
    bool bz=0;
    for(int i=0;i<=lim-n;i++){
        bool bj=0;
        for(int j=0;j<n;j++){
            if(s[j]!=t[i+j]) bj=1;
        }
        if(!bj){ bz=1;break; }
    }
    if(!bz) return;
    int cnt=0;
    for(int i=0;i<lim;i++){
        string o;
        o.clear();
        for(int j=i;j<lim;j++){
            o+=t[j];
            if(o<s) cnt++;
        }
    }
    if(cnt==k){
        flag=1;
        return;
    }
}
void dfs(int x){
    if(x>lim){
        check();
        return;
    }
    if(flag) return;
    a[x]=1,dfs(x+1);
    if(flag) return;
    a[x]=0,dfs(x+1);
}
int val[20005];
void work(){
    scanf("%d%d",&n,&k);
    cin>>s;
    if(C<=3){
        flag=0;
        for(lim=n;lim<=17;lim++){
            dfs(1);
            if(flag) break;
        }
        if(!flag) printf("Impossible\n");
        else cout<<t<<endl;
    }
    if(4<=C&&C<=6){
        int now=0;
        now+=(n+2)*(n-1)/2;
        if(now>k){
            printf("Impossible\n");
            return;
        }
        int tot=0,v=n-1;
        now=k-now;
        while(now){
            if(now-v>=0) val[++tot]=0,now-=v,v++,v=min(v,n-1);
            else val[++tot]=1,v=1;
        }
        while(tot) printf("%d",val[tot--]);
        for(int i=1;i<=n;i++) printf("0");
        printf("\n");
    }
    if(7<=C&&C<=9){
        int now=(n+2)*(n-1)/2;
        if(now>k){
            printf("Impossible\n");
            return;
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int _;
    scanf("%d%d",&C,&_);
    while(_--) work();
}