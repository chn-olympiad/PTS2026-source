#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
string str;
int s;
void subA(){
    if(n==1){
        printf("Impossible\n");
        return;
    }
    for(int res=n;;res++){
        long long cnt=1ll*(res+(res-n+2))*(n-1)/2;
        if(cnt==k){
            for(int i=1;i<=res;i++)printf("0");
            printf("\n");
            return ;
        }else if(cnt>k){
            printf("Impossible\n");
            return ;
        }
    }
}
int getp(int s,int p){
    return ((s>>(p-1))&1);
}
bool cmp(int s,int x,int y,int l,int r){
    int cur=0;
    while(true){
        if(x+cur>y&&l+cur>r)return false;
        if(x+cur>y)return true;
        if(l+cur>r)return false;
        if(getp(s,x+cur)>getp(s,l+cur))return false;
        if(getp(s,x+cur)<getp(s,l+cur))return true;
        cur++;
    }
}
void bf(){
    s=0;
    reverse(str.begin(),str.end());
    for(char ch:str){
        s=s*2+(ch-'0');
    }
    for(int res=n;res<=15;res++){
        for(int t=0;t<(1<<res);t++){
            bool flag=false;
            int pos=1;
            for(int l=1,r=n;r<=res;l++,r++){
                bool ok=true;
                for(int i=1;i<=n;i++){
                    if(getp(s,i)!=getp(t,l+i-1)){
                        ok=false;
                        break;
                    }
                }
                if(ok){
                    pos=l-1;
                    flag=true;
                    break;
                }
            }
            long long cnt=0;
            for(int l=1;l<=res;l++){
                for(int r=l;r<=res;r++){
                    if(cmp(t,l,r,pos+1,pos+n))cnt++;
                }
            }
            if(flag&&cnt==k){
                for(int i=1;i<=res;i++){
                    printf("%d",getp(t,i));
                }
                printf("\n");
                return;
            }
        }
    }
    printf("Impossible\n");
}
void work(){
    scanf("%d%d",&n,&k);
    cin>>str;
    bool flag=true;
    for(char ch:str){
        if(ch=='1')flag=false;
    }
    if(flag){
        subA();
    }else{
        bf();
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&t);
    while(t--){
        work();
    }
}