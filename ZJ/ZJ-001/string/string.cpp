#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll inf = 1e18;
#define Max(x,y) x = max(x,y)
#define Min(x,y) x = min(x,y)
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w = 1; n = 0; char ch = getchar();
    while (!isdigit(ch) && ch!=EOF){
        if (ch=='-') w = -1;
        ch = getchar();
    }
    while (isdigit(ch) && ch!=EOF){
        n = n*10 + ch-'0';
        ch = getchar();
    }
    n *= w;
}
const ll N = 205, L = 505, K = 3005;
ll n,m;
char ch[N]; ll a[N];
ll lc[N][N];
ll to[N][2], vk[N][2], vb[N][2], fn[N], fv[N][N];
bitset<K> f[L][N][2];
bool cmp(ll lim,ll p,ll o){
    if (lim==n && lc[1][p]==n) return false;
    if (lc[1][p]<lim-p+1) return a[p+lc[1][p]] < a[1+lc[1][p]];
    return o < a[1+(lim-p+1)];// a[lim+1] < o;
    // return a[1+(lim-p+1)] > a[lim+1];
}
ll end_calc(ll x){
    ll i, ans = 0;
    fr(i,1,x){
        ll mx = min(x-i+1,n-1);
        if (lc[1][i]<x-i+1 && ch[1+lc[1][i]]<ch[i+lc[1][i]]) Min(mx,lc[1][i]);
        fv[x][i] = mx;
        // if (lc[1][i]>x-i+1) continue;
        // if (ch[1+lc[1][i]]<ch[x+lc[1][i]]) continue;
        ans += mx;
    }
    return ans;
}
void init(){
    ll i,o,j,k;
    memset(lc,0,sizeof(lc));
    fr(i,1,n){
        fr(j,1,n){
            ll k = 0;
            while (max(i,j)+k<=n && a[i+k]==a[j+k]) k++;
            lc[i][j] = k;
        }
    }
    memset(vk,0,sizeof(vk)), memset(vb,0,sizeof(vb)), memset(fn,0,sizeof(fn));
    fr(i,0,n) fn[i] = end_calc(i);
    fr(i,0,n) fr(o,0,1){
        fr(j,1,i+1)
            if (lc[1][j]>=i-j+1 && a[i-j+2]==o) break;
        // printf("i = %lld , j = %lld\n",i,j);
        to[i][o] = i-j+2;
        fr(k,1,min(i,j-1)){
            vb[i][o] += fv[i][k];
            if (cmp(i,k,o)){
                vk[i][o]++;
                // vb[i][o] += 
                // if (i==n && lc[1][k]==n) 
                // if (lc[1][k]<i-k+1) vb[i][o] += i-(k+lc[1][k]);
            }
            // else {
                // 
            // }
        }
        if (!to[i][o]){
            if (o<a[1]) vk[i][o]++;
        }
        // printf("%lld + %lld : to = %lld , vk = %lld , vb = %lld\n",i,o,to[i][o],vk[i][o],vb[i][o]);
    }
}
bool check(ll len){
    // printf("check %lld\n",len);
    ll i,j,k,p,tk;
    fr(i,0,len+2)
        fr(j,0,n+1) fr(p,0,1) f[i][j][p].reset();// memset(f[i],0,sizeof(f[i]));
    f[0][0][0][0] = 1;
    fr(i,1,len){
        fr(j,0,min(n,i)) fr(p,0,1){
            // if (j==n) f[i-1][j][k][1] = true;
            tk = vk[j][0]*(len-i+1)+vb[j][0];
            // printf("i = %lld , j = %lld , p = %lld , + 0 : tk = %lld\n",i,j,k,p,tk);
            if (tk<=m)
                f[i][to[j][0]][p|(to[j][0]==n)] |= f[i-1][j][p]<<tk;
                // f[i][to[j][0]][tk][p|(to[j][0]==n)] = true;
            tk = vk[j][1]*(len-i+1)+vb[j][1];
            // printf("i = %lld , j = %lld , p = %lld , + 1 : tk = %lld\n",i,j,k,p,tk);
            if (tk<=m)
                f[i][to[j][1]][p|(to[j][1]==n)] |= f[i-1][j][p]<<tk;
                // f[i][to[j][1]][tk][p|(to[j][1]==n)] = true;
        }
    }
    fr(i,0,n){
        // printf("%lld : fn = %lld , %lld\n",i,fn[i],f[len][i][m-fn[i]][1]);
        if (fn[i]<=m && f[len][i][1][m-fn[i]]) return true;
    }
    return false;
}
void print(ll len,ll i,ll j,ll k,ll p){
    // printf("%lld %lld %lld %lld %lld\n",len,i,j,k,p);
    // printf("f = %lld\n",f[i][j][p][k]);
    if (!i) return ;
    ll ii=i-1,jj,kk,pp;
    fr(jj,0,min(n,ii+1)) fr(kk,0,m) fr(pp,0,1) if (f[ii][jj][pp][kk]){
        // printf("%lld %lld %lld\n",to[jj][0],kk+vk[jj][0]*(len-i+1)+vb[jj][0],pp|(to[jj][0]==n));
        if (to[jj][0]==j && kk+vk[jj][0]*(len-i+1)+vb[jj][0]==k && (pp|(to[jj][0]==n))==p){
            print(len,ii,jj,kk,pp);
            putchar('0');
            return ;
        }
        // printf("%lld %lld %lld\n",to[jj][1],kk+vk[jj][1]*(len-i+1)+vb[jj][1],pp|(to[jj][1]==n));
        if (to[jj][1]==j && kk+vk[jj][1]*(len-i+1)+vb[jj][1]==k && (pp|(to[jj][1]==n))==p){
            print(len,ii,jj,kk,pp);
            putchar('1');
            return ;
        }
    }
    // printf("!!!\n");
}
struct SPE_SOLVE{
    ll v[K], f[K][2], pr1[K][2], pr2[K][2], d[K][2];
    void print(ll x,ll o){
        ll i,j,k;
        // printf("\nd = %lld\n",d[x][o]);
        if (!pr1[x][o]){
            fr(i,1,d[x][o]) putchar('0');
            return ;
        }
        print(pr1[x][o],pr2[x][o]);
        putchar('1');
        fr(i,1,d[x][o]) putchar('0');
    }
    void solve(){
        ll i,j,o,p;
        memset(f,0x3f,sizeof(f));
        f[0][0] = 0;
        fr(i,0,m){
            ll s = 0;
            if (i>=n-1) s = (i-n+2)*(n-1) + (n-2)*(n-1)/2;
            else s = i*(i+1)/2;
            if (s<=m){
                // printf("i = %lld , s = %lld\n",i,s);
                if (i<f[s][i>=n]) f[s][i>=n] = i, pr1[s][i>=n] = pr2[s][i>=n] = 0, d[s][i>=n] = i;
                // Min( f[s][i>=n] , i );
            }
            v[i] = s;
        }
        fr(i,0,m) fr(o,0,1) if (f[i][o]<inf)
            fr(j,0,m)
                if (i+v[j]<=m){
                    ll ii = i+v[j], oo = o|(j>=n);
                    if (f[i][o]+j+1<f[ii][oo]) f[ii][oo] = f[i][o]+j+1, pr1[ii][oo] = i, pr2[ii][oo] = o, d[ii][oo] = j;
                    // Min( f[i+v[j]][o|(j>=n)] , i+j+1 );
                }
        if (f[m][1]>inf){
            printf("Impossible\n");
            return ;
        }
        print(m,1), putchar('\n');
    }
}Spe;
void work(){
    ll i,j,k;
    read(n), read(m);
    scanf("%s",ch+1), ch[n+1] = ch[n+2] = ch[n+3] = '#';
    memset(a,-1,sizeof(a));
    ll ss = 0;
    fr(i,1,n) a[i] = ch[i]-'0', ss += a[i];
    if (!ss){
        Spe.solve();
        return ;
    }
    // if (!ss && (n*(n+1)/2-1)>m){ printf("Impossible\n"); return ; }
    init();
    // printf("check 4 = %lld\n",check(4));
    // return ;
    if (fn[n]>m){
        printf("Impossible\n");
        return ;
    }
    fr(i,n,L-5){//!!!
        bool flag = check(i);
        ll s = 0, mx = -1;
        fr(k,1,m){
            fr(j,0,n)
                if (fn[j]<=k && f[i][j][1][k-fn[j]]){
                    s++;
                    mx = k;
                    break;
                }
        }
        // printf("%lld %lld\n",s,mx);
        if (!flag) continue;
        // if (!check(i)) continue;
        ll x = -1;
        fr(j,0,n)
            if (fn[j]<=m && f[i][j][1][m-fn[j]]) x = j;
        // printf("x = %lld\n",x);
        print(i,i,x,m-fn[x],1), putchar('\n');
        return ;
    }
    printf("Impossible\n");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll cid,qt; read(cid), read(qt);
    while (qt--) work();
    return 0;
}
//g++ string.cpp -o a -Wall -O2