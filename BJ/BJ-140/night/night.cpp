#include<iostream>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
#define ls (x<<1)
#define rs (x<<1|1)
using namespace std;
typedef long long ll;
const int maxn=255,mod=998244353;
int a1[maxn],ab[maxn],at[maxn<<1],in,im,ic,it;
inline void force(){
    int S=(1<<(in-im))-1;
    rep(v1,0,S){
        int l=in+1,r=in*2;
        rep(v2,1,in)at[v2+in]=a1[v2];
        rep(v2,0,in-im-1){
            if((v1>>v2)&1){
                at[++r]=at[l]^at[l+1];
                l+=2;
            }
            else{
                at[--l]=at[r]^at[r-1];
                r-=2;
            }
        }
        bool flag=true;
        // cout<<v1<<endl;
        // rep(v2,l,r)cout<<at[v2]<<' ';
        // cout<<endl;
        rep(v2,l,r)if(at[v2]!=ab[v2-l+1]){
            flag=false;
            break;
        }
        if(flag){
            printf("Yes\n");
            rep(v2,0,in-im-1){
                if((v1>>v2)&1)printf("1 ");
                else printf("2 ");
            }
            printf("\n");
            return;
        }
    }
    printf("No\n");
}
inline void solve1(){
    int s=0;
    rep(v1,1,in)s^=a1[v1];
    if(s==ab[1]){
        printf("Yes\n");
        rep(v1,1,in-im)printf("1%c",v1==in-im?'\n':' ');
    }
    else printf("No\n");
}
inline void solve2(){
    
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>ic>>it;
    while(it--){
        scanf("%d %d",&in,&im);
        rep(v1,1,in)scanf("%d",a1+v1);
        rep(v1,1,im)scanf("%d",ab+v1);
        if(in==im){
            bool flag=true;
            rep(v1,1,in)if(a1[v1]!=ab[v1]){
                flag=false;
                break;
            }
            printf(flag?"Yes\n\n":"No\n");
        }
        else if(ic<=2)force();
        else if(im==1)solve1();
        else if(im==2)solve2();
    }
    return 0;
}