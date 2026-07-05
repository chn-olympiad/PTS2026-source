#include<bits/stdc++.h>
using namespace std;
const int N=200+5,inf =1e9;
int c,T;
int n,k;
char s[N],str[N];
int C[N][N];
int bl[N];
bool check(int mid){
    
    for(int i=0;i<=mid-n;i++){
        int j= mid-n-i;
        for(int st1=0;st1<(1<<i);st1++){
            for(int st2=0;st2<(1<<j);st2++){
                int ans=0;
                int cnt=0;
                for(int ii=0;ii<i;ii++){
                    if(st1&1<<ii)str[++cnt] ='1';
                    else str[++cnt]= '0';
                }
                for(int jj=1;jj<=n;jj++){
                    str[++cnt] = s[jj];
                }

                for(int jj=0;jj<j;jj++){
                    if(st2&1<<jj)str[++cnt] ='1';
                    else str[++cnt]= '0';
                }
                
                for(int ii=1;ii<=cnt;ii++){
                    
                    for(int jj=ii;jj<=cnt;jj++){
                        if(jj-ii+1>n) break;
                        if(str[jj] < s[jj-ii+1]){
                            ans+= (cnt-jj+1);break;
                        }
                        else if(str[jj] > s[jj-ii+1])break;
                        else if(jj-ii+1 !=n)ans++;
                    }
                }
               // cout<<str+1<<" "<<ans<<endl;
                //ans--;
                if(ans==k){
                    for(int j=1;j<=mid;j++){
                        cout<<str[j];
                    }
                    puts("");
                    return true;
                }
            }
        }
    }
    return false;
}
int B[N],Maxp;
bool dfs(int p,int x,int y,int kk,int op){
    if(y && !kk && p==0){
        if(op==1){
            for(int i=1;i<=Maxp;i++){
            for(int j=1;j<=B[i];j++){
                cout<<"0";
            }
            if(i!=Maxp)cout<<"1";
        }
        for(int i=1;i<=x;i++)
            cout<<"1";
        }
        
        return true;
    }
    if(kk<0)return false;
    if(p==0)return false;
    if(x<p) return false;
    for(int i=1;i<=x;i++){
        B[p] = i;
        if(dfs(p-1,x-i,y||i>=n,kk-bl[i],op))return true;
    }
    return false;

}
bool solve1(int mid ,int op){
    int flag=0;
    for(int i=1;i<=mid;i++){
        Maxp=i;
        if(dfs(i,mid-i+1,0,k,op)){
            return true;
        }
    }
    if(!flag)return false;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        for(int i=1;i<=200;i++){
            for(int j=1;j<=min(i,n-1);j++){
                bl[i]+=(i-j+1);
            }
        }
        if(c<=3){
            int flag=0;
            for(int i=n;i<=15;i++){
                if(check(i)){
                    flag=1;
                    break;
                }
            }
            if(!flag)puts("Impossible");
            continue;
        }
        if(c<=6){
            int l=n,r=200,ans;
            while(l<=r){
                int mid=l+r>>1;
                if(solve1(mid,0)){
                    
                    ans=mid;
                    r=mid-1;
                }else l=mid+1;
            }
            solve1(ans,1);

            continue;
        }
    }
    return 0;
}
//g++ string.cpp -o string.exe -std=gnu++14 -O2 -static