#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
#include<cstring>
using namespace std;
const int MX=160000000;
int cid,T,n,K,B,cnt1,cnt2,nx[205][2],dl[205][2],bor[205],sd[205];
char str[205];
int pre[160000005],st[160000005];
int comp(int& sy,int& ky,int& i,int& j,int& k){
    return k+j*(B+1)+i*(K+1)*(B+1)+(sy<<1|ky)*(n+1)*(K+1)*(B+1);
}
void unc(int& sy,int& ky,int& i,int& j,int& k,int t){
    k=t%(B+1);t/=B+1;
    j=t%(K+1);t/=K+1;
    i=t%(n+1);t/=n+1;
    ky=t&1;
    sy=t>>1;
}
void check(int& sy,int& ky,int& i,int& j,int& k,int& bs,int& x){
    int t=comp(sy,ky,i,j,k);
    if(!pre[t]){
        pre[t]=(x<<1|bs);
        ++cnt2;
        st[MX-cnt2]=t;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>cid>>T;
    while(T--){
        cin>>n>>K>>str+1;B=sqrt(K);if(B<K)B++;
        for(int i=2;i<=n;++i){
            int j=bor[i-1];
            while(j&&str[j+1]!=str[i])j=bor[j];
            if(str[j+1]==str[i])bor[i]=j+1;
            else bor[i]=0;
        }
        for(int i=0;i<=n;++i)for(int j=0;j<=1;++j){
            int u=i;
            while(u&&str[u+1]!='0'+j)u=bor[u];
            if(str[u+1]=='0'+j)nx[i][j]=u+1;
            else nx[i][j]=0;
            u=i;dl[i][j]=0;sd[i]=0;
            while(1){
                if(u&&u<n)sd[i]++;
                if(str[u+1]>'0'+j)dl[i][j]++;
                if(!u)break;
                u=bor[u];
            }
            //printf("%d %d %d %d\n",i,j,nx[i][j],dl[i][j]);
        }
        memset(pre,0,4*(4*(n+1)*(K+1)*(B+1)+5));
        st[cnt1=1]=K*(B+1);cnt2=0;
        int ed=-1;
        while(cnt1){
            cnt2=0;
            for(int T=1;T<=cnt1;++T){
                int x=st[T];
                int sy_,ky_,i_,j_,k_;unc(sy_,ky_,i_,j_,k_,x);
                //printf("%d %d %d %d %d %d\n",x,sy_,ky_,i_,j_,k_);
                if(j_==0&&ky_==1&&(sy_==0||k_==0)){
                    ed=x;
                    break;
                }
                for(int T_=0;T_<=1;++T_){
                    int sy=sy_,ky=ky_,i=nx[i_][T_],j=j_-sd[i],k=k_;
                    if(i==n)ky=1;
                    if(sy==0){
                        k+=dl[i_][T_];
                        j-=k;
                        if(j<0)continue;
                        if(k<=B)check(sy,ky,i,j,k,T_,x);
                        else{
                            sy=1;
                            for(int g=0;;++g){
                                check(sy,ky,i,j,g,T_,x);
                                j-=k;
                                if(j<0)break;
                            }
                        }
                    }
                    else if(sy==1){
                        j-=dl[i_][T_]*k;
                        k--;
                        if(j<0||k<0)continue;
                        check(sy,ky,i,j,k,T_,x);
                    }
                }
            }
            if(ed!=-1)break;
            if(cnt2<=MX-cnt2){
                for(int i=1;i<=cnt2;++i)st[i]=st[MX-i];
            }
            else reverse(st+1,st+MX);
            cnt1=cnt2;
        }
        if(ed==-1)cout<<"Impossible\n";
        else{
            vector<char> vc;
            while(ed!=K*(B+1)){
                //printf("%d\n",ed);
                vc.push_back((pre[ed]&1)+'0');
                ed=pre[ed]>>1;
            }
            for(int i=vc.size()-1;i>=0;--i)cout<<vc[i];cout<<'\n';
        }
    }
    return 0;
}