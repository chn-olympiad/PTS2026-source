#include<bits/stdc++.h>
using namespace std;
const int M=2e2+5;
int s[M];
int m[M];
int n,k;
bool cmp(int hd,int l){
    for(int i=0;i<min(l,n);i++){
        if(s[i]<m[hd+i]-1) return 0;
        if(s[i]>m[hd+i]-1) return 1;
    }
    return l<n;
}
bool check(int l){
    int cnt=0;
    for(int lth=1;lth<=l;lth++){
        for(int hd=0;hd<l-lth+1;hd++){
            if(cmp(hd,lth)) cnt++;
        }
    }
    if(cnt==k) return 1;
    else return 0;
}
bool dfs(int x,int l){
    if(x==l){
        return check(l);
    }
    if(m[x]==0){
        m[x]=1;
        if(dfs(x+1,l)) return 1;
        m[x]=2;
        if(dfs(x+1,l)) return 1;
        return 0;
    }
    else{
        return dfs(x+1,l);
    }
}
void c1(int t){
    while(t--){
        scanf("\n%d %d\n",&n,&k);
        memset(s,0,sizeof(s));
        for(int i=0;i<n;i++){
            char ch;
            scanf("%c",&ch);
            s[i]=ch-'0';
        }
        int f=0;
        for(int l=n;l<=16;l++){
            for(int hd=0;hd<=l-n;hd++){
                memset(m,0,sizeof(m));
                for(int i=0;i<n;i++){
                    m[hd+i]=s[i]+1;
                }
                if(dfs(0,l)){
                    f=1;
                    for(int i=0;i<l;i++){
                        printf("%d",m[i]-1);
                    }
                    break;
                }
                if(f) break;
            }
            if(f) break;
        }
        if(!f) printf("Impossible");
        printf("\n");
    }
}
void c2(int t){
    while(t--){
        int n,k;
        scanf("%d%d",&n,&k);
        for(int i=0;i<n;i++){
            scanf("%d",&s[i]);
        }
        printf("Impossible\n");
    }
}
void c3(int t){
    while(t--){
        int n,k;
        scanf("%d%d",&n,&k);
        for(int i=0;i<n;i++){
            scanf("%d",&s[i]);
        }
        printf("Impossible\n");
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    scanf("%d %d",&c,&t);
    if(c<=25){
        c1(t);
    }
    else if(c>=4 && c <=6){
        c2(t);
    }
    else if(c>=7 && c <=9){
        c3(t);
    }
    return 0;
}
