/*

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

*/
#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef pair<int,int>P;
const int MAXN=2005,inf=0x3f3f3f3f;
int K,n,k,ans,a[MAXN],w[MAXN],ww[MAXN],f[MAXN],fr[MAXN];
int g[55][MAXN][75][2];
struct node{
int n1,n2,n3,n4,n5;
}gr[55][MAXN][75][2],nw;
int b[MAXN],fs[MAXN];
bool check(int tn){
    if(tn<n)return 0;
    bool fs1=0;
    for(int i=1;i<=tn;i++){
        bool flag=1;
        for(int j=i;j<=i+n-1;j++){
            if(j>tn||a[j-i+1]!=b[j])flag=0;
        }
        fs1|=flag;
    }
    if(!fs1)return 0;
    int s=0;
    for(int i=1;i<=tn;i++){
        for(int j=i;j<=tn;j++){
            int flag=0;
            for(int k=i;k<=j;k++){
                if(b[k]<a[k-i+1]&&k-i+1<=n){flag=1;break;}
                if(b[k]>a[k-i+1]||k-i+1>n){flag=-1;break;}
            }
            if(flag==1||flag==0&&j-i+1<n)s++;
        }
    }
    //cout<<"!"<<s<<"\n";
    return s==k;
}
void dfs(int x){
    if(check(x)){
        if(x<ans){ans=x;for(int i=1;i<=x;i++)fs[i]=b[i];}
        return ;
    }
    if(x==15)return ;
    b[x+1]=0;dfs(x+1);
    b[x+1]=1;dfs(x+1);
}
inline void mn(int &x,int y){x=min(x,y);}
void solve(){
    cin>>n>>k;string t;cin>>t;ans=inf;
    for(int i=1;i<=n;i++)a[i]=t[i-1]-'0';
    if(K<=3){
        dfs(0);
        if(ans==inf)cout<<"Impossible\n";
        else{for(int i=1;i<=ans;i++)cout<<fs[i];cout<<"\n";}
        return ;
    }
    if(K>=4&&K<=6){
        for(int i=1;i<=k;i++){
            if(i<n)w[i]=w[i-1]+i;
            else w[i]=w[i-1]+n-1;
        }
        if(w[n]>k){cout<<"Impossible\n";return ;}
        if(w[n]==k){for(int i=1;i<=n;i++)cout<<0;cout<<"\n";return ;}
        memset(f,0x3f,sizeof(f));
        for(int i=n;i<=k;i++)if(w[i]<=k)f[w[i]]=i,fr[w[i]]=i;
        for(int i=1;i<=k;i++){
            for(int j=0;j<=k;j++){
                if(w[i]+j<=k){
                    if(f[w[i]+j]>f[j]+i+1)f[w[i]+j]=f[j]+i+1,fr[w[i]+j]=i;
                }
            }
        }
        if(f[k]<inf){
                int fss=0;
            while(k){
                int tmp=fr[k];
                for(int i=1;i<=tmp;i++)b[++fss]=0;
                k=k-w[tmp];
                if(k)b[++fss]=1;
            }
            reverse(b+1,b+1+fss);
            //cout<<"?"<<check(fss)<<"\n";
            for(int i=1;i<=fss;i++)cout<<b[i];
            cout<<"\n";
        }
        else cout<<"Impossible\n";
        return ;
    }
    for(int i=1;i<=70;i++)ww[i]=ww[i-1]+i;
    for(int i=1;i<=k;i++){
        if(i<n)w[i]=w[i-1]+i;
        else w[i]=w[i-1]+n-1;
    }
    if(w[n]>k){cout<<"Impossible\n";return ;}
    if(w[n]==k){for(int i=1;i<=n;i++)cout<<1;cout<<"\n";return ;}
    memset(g,0x3f,sizeof(g));
    g[0][0][0][0]=0;
    for(int _=1;_<=35;_++){
        if(_&1){//0
            for(int i=0;i<=k;i++){
                for(int j=0;j<=70;j++){
                    for(int mt=0;mt<=1;mt++){
                    if(g[_-1][i][j][mt]>=ans)continue;
                    for(int l=1;l<=70;l++){
                            if(i+j*l+ww[l]<=k&&j+l<=70){
                                if(g[_][i+j*l+ww[l]][j+l][mt]>g[_-1][i][j][mt]+l){
                                    g[_][i+j*l+ww[l]][j+l][mt]=g[_-1][i][j][mt]+l;
                                    gr[_][i+j*l+ww[l]][j+l][mt]=node{_-1,i,j,mt,l};
                                }
                                //mn(g[_][i+j*l+ww[l]][j+l][mt],g[_-1][i][j][mt]+l);
                                if(mt&&i+j*l+ww[l]==k&&g[_][i+j*l+ww[l]][j+l][mt]<ans)
                                    ans=g[_][i+j*l+ww[l]][j+l][mt],nw=node{_,i+j*l+ww[l],j+l,mt,0};
                            }
                        }
                    }
                }
            }
        }
        else{
            for(int i=0;i<=k;i++){
                for(int j=0;j<=70;j++){
                    for(int mt=0;mt<=1;mt++){
                    if(g[_-1][i][j][mt]>=ans)continue;
                    for(int l=1;l<=k&&i+j*l+ww[min(n-1,l)]+(l-min(n-1,l))*(n-1)<=k;l++){

                            int tmt=mt|(l>=n);
                            int s1=i+j*l+w[l];
                            if(s1==k&&tmt){
                                if(ans>g[_-1][i][j][mt]+l)ans=g[_-1][i][j][mt]+l,nw=node{_-1,i,j,mt,l};
                                //ans=min(ans,g[_-1][i][j][mt]+l);
                                //if(g[_-1][i][j][mt]+l<inf)cout<<"?"<<j<<" "<<l<<" "<<g[_-1][i][j][mt]+l<<'\n';
                            }
                            s1=i+j*l+ww[min(n-1,l)]+(l-min(n-1,l))*(n-1);

                            if(s1<=k&&j+min(n-1,l)<=70){
                                    if(g[_][s1][j+min(n-1,l)][tmt]>g[_-1][i][j][mt]+l){
                                        g[_][s1][j+min(n-1,l)][tmt]=g[_-1][i][j][mt]+l;
                                        gr[_][s1][j+min(n-1,l)][tmt]=node{_-1,i,j,mt,l};
                                    }
                                    //mn(g[_][s1][j+min(n-1,l)][tmt],g[_-1][i][j][mt]+l);
                            }
                        }
                    }
                }
            }
        }
    }
    if(ans<inf){
        int fss=0;
        while(1){
            for(int i=1;i<=nw.n5;i++)b[++fss]=(nw.n1&1);
            if(nw.n1==0)break;
            nw=gr[nw.n1][nw.n2][nw.n3][nw.n4];
        }
        reverse(b+1,b+1+fss);
        //cout<<"\n";
        //cout<<check(fss)<<"\n";
        for(int i=1;i<=fss;i++)cout<<b[i];cout<<"\n";
        //cout<<ans<<"\n";
    }
    else{
        ans=inf;
        memset(g,0x3f,sizeof(g));
        g[0][0][0][0]=0;
        for(int _=1;_<=35;_++){
            if(_%2==0){//0
                for(int i=0;i<=k;i++){
                    for(int j=0;j<=70;j++){
                        for(int mt=0;mt<=1;mt++){
                        if(g[_-1][i][j][mt]>=ans)continue;
                        for(int l=1;l<=70;l++){
                                if(i+j*l+ww[l]<=k&&j+l<=70){
                                    if(g[_][i+j*l+ww[l]][j+l][mt]>g[_-1][i][j][mt]+l){
                                        g[_][i+j*l+ww[l]][j+l][mt]=g[_-1][i][j][mt]+l;
                                        gr[_][i+j*l+ww[l]][j+l][mt]=node{_-1,i,j,mt,l};
                                    }
                                    //mn(g[_][i+j*l+ww[l]][j+l][mt],g[_-1][i][j][mt]+l);
                                    if(mt&&i+j*l+ww[l]==k&&g[_][i+j*l+ww[l]][j+l][mt]<ans)
                                        ans=g[_][i+j*l+ww[l]][j+l][mt],nw=node{_,i+j*l+ww[l],j+l,mt,0};
                                }
                            }
                        }
                    }
                }
            }
            else{
                for(int i=0;i<=k;i++){
                    for(int j=0;j<=70;j++){
                        for(int mt=0;mt<=1;mt++){
                        if(g[_-1][i][j][mt]>=ans)continue;
                        for(int l=1;l<=k&&i+j*l+ww[min(n-1,l)]+(l-min(n-1,l))*(n-1)<=k;l++){

                                int tmt=mt|(l>=n);
                                int s1=i+j*l+w[l];
                                if(s1==k&&tmt){
                                    if(ans>g[_-1][i][j][mt]+l)ans=g[_-1][i][j][mt]+l,nw=node{_-1,i,j,mt,l};
                                    //ans=min(ans,g[_-1][i][j][mt]+l);
                                    //if(g[_-1][i][j][mt]+l<inf)cout<<"?"<<j<<" "<<l<<" "<<g[_-1][i][j][mt]+l<<'\n';
                                }
                                s1=i+j*l+ww[min(n-1,l)]+(l-min(n-1,l))*(n-1);

                                if(s1<=k&&j+min(n-1,l)<=70){
                                        if(g[_][s1][j+min(n-1,l)][tmt]>g[_-1][i][j][mt]+l){
                                            g[_][s1][j+min(n-1,l)][tmt]=g[_-1][i][j][mt]+l;
                                            gr[_][s1][j+min(n-1,l)][tmt]=node{_-1,i,j,mt,l};
                                        }
                                        //mn(g[_][s1][j+min(n-1,l)][tmt],g[_-1][i][j][mt]+l);
                                }
                            }
                        }
                    }
                }
            }
        }
        if(ans<inf){
            int fss=0;
            while(1){
                for(int i=1;i<=nw.n5;i++)b[++fss]=1-(nw.n1&1);
                if(nw.n1==0)break;
                nw=gr[nw.n1][nw.n2][nw.n3][nw.n4];
            }
            reverse(b+1,b+1+fss);
            //cout<<"\n";
            //cout<<check(fss)<<"\n";
            for(int i=1;i<=fss;i++)cout<<b[i];cout<<"\n";
        }
        else cout<<"Impossible\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;cin>>K>>T;
    while(T--)solve();
    return 0;
}
/*

7 5
7 1997
1111111
48 1592
111111111111111111111111111111111111111111111111
1 1997
1
47 560
11111111111111111111111111111111111111111111111
9 1202
111111111
*/
