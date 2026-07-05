#include<iostream>
#include<bitset>
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,l,r) for(int i=(l);i>=(r);i--)
#define ls (x<<1)
#define rs (x<<1|1)
using namespace std;
const int maxn=205,maxk=3e3+5;
typedef long long ll;
char s[maxn];
int st[maxn],ic,it,in,ik;
bitset<2002> f[maxk<<1][2];
inline void force(){
    rep(v1,in,15){
        int S=(1<<v1)-1;
        rep(v2,0,S){
            int cnt=0;
            bool flag=false;
            rep(v3,1,v1){
                rep(v4,1,min(in,v1-v3+1)){
                    // cout<<v3<<' '<<v4<<' '<<((v2>>(v4+v3-2))&1)<<' '<<s[v4]<<endl;
                    if(((v2>>(v4+v3-2))&1)<s[v4]-'0'){
                        cnt+=v1-v3+1-v4+1;
                        break;
                    }
                    else if(((v2>>(v4+v3-2))&1)>s[v4]-'0')break;
                    else if(v4<in)cnt++;
                    else flag=true;
                }
                if(cnt>ik)break;
            }
            // cout<<v1<<'-'<<v2<<' '<<cnt<<' '<<flag<<endl;
            if(cnt==ik&&flag){
                rep(v3,0,v1-1)printf("%d",(v2>>v3)&1);
                printf("\n");
                return;
            }
        }
    }
    printf("Impossible\n");
}
inline int cal(int x){
    if(x<in)return x*(x+1)/2;
    return x*(in-1)-(in-1)*(in-2)/2;
}
inline void solve(int c0,int c1){
    // cout<<c0<<' '<<c1<<endl;
    if(!c1){
        int lim=4000;
        rep(v1,0,lim){
            int num=cal(v1);
            if(num>ik)break;
            // cout<<v1<<' '<<num<<endl;
            f[v1][(v1>=in)][num]=true;
        }
        int ed=0;
        rep(v1,1,lim){
            rep(v2,0,1)f[v1][v2]=0;
            rep(v2,0,v1-2){
                int kon=v1-v2-1,num=cal(kon);
                if(num>ik)continue;
                // cout<<v1<<' '<<kon<<' '<<num<<endl;
                if(kon>=c0){
                    f[v1][1]|=(f[v2][0]|f[v2][1])<<num;
                }
                else{
                    rep(v3,0,1)f[v1][v3]|=f[v2][v3]<<num;
                }
            }
            if(f[v1][1][ik]){
                ed=v1;
                break;
            }
        }
        if(!ed){
            printf("Impossible\n");
            return;
        }
        // cout<<ed<<endl;
        int x=ed,y=ik,p=1,tp=0;
        while(x){
            if(p==(x>=in)&&y==cal(x)){
                st[++tp]=x;
                break;
            }
            rep(v2,0,x-2){
                int kon=x-v2-1,num=cal(kon);
                if(num>y)continue;
                bool flag=false;
                if(kon>=c0){
                    rep(v3,0,1)if(f[v2][v3][y-num]){
                        st[++tp]=kon;
                        x=v2;
                        p=v3;
                        y-=num;
                        flag=true;
                        break;
                    }
                }
                else{
                    if(f[v2][p][y-num]){
                        st[++tp]=kon;
                        x=v2;
                        y-=num;
                        flag=true;
                        break;
                    }
                }
                if(flag)break;
            }
        }
        per(v1,tp,1){
            rep(v2,1,st[v1])printf("0");
            if(v1!=1)printf("1");
            else printf("\n");
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>ic>>it;
    while(it--){
        scanf("%d %d %s",&in,&ik,s+1);
        if(ic<=3)force();
        else{
            int cnt=0;
            rep(v1,1,in)cnt+=(s[v1]=='0');
            solve(cnt,in-cnt);
        }
        // break;
    }
    return 0;
}