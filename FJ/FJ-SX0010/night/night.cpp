#include<bits/stdc++.h>
constexpr int rSiz=1<<21;
char rBuf[rSiz],*p1=rBuf,*p2=rBuf;
#define gc() (p1==p2&&(p2=(p1=rBuf)+fread(rBuf,1,rSiz,stdin),p1==p2)?EOF:*p1++)
template<class T>void rd(T&x){
	char ch=gc();
	for(;ch<'0'||ch>'9';ch=gc());
	for(x=0;ch>='0'&&ch<='9';ch=gc())
		x=(x<<1)+(x<<3)+(ch^48);
}
constexpr int _=255;
int C;
int n,m,a[_],b[_],c[_];
int d[_];
bool ok;
void dfs(int x){
	if(x>n-m){
		int l=100,r=l+n-1;
		for(int i=l;i<=r;++i)d[i]=a[i-l+1];
		for(int i=1;i<=n-m;++i){
			if(c[i]==1){
				d[r+1]=d[l]^d[l+1];
				++r;l+=2;
			}
			else{
				d[l-1]=d[r]^d[r-1];
				--l;r-=2;
			}
		}
		for(int i=l;i<=r;++i){
			if(d[i]^b[i-l+1])return;
		}
		ok=1;
		return;
	}
	c[x]=1;
	dfs(x+1);
	if(ok)return;
	c[x]=2;
	dfs(x+1);
}
void Diving1(){
	rd(n),rd(m);
	for(int i=1;i<=n;++i)rd(a[i]);
	for(int i=1;i<=m;++i)rd(b[i]);
	if(C<=2){
		ok=0;
		dfs(1);
		if(ok){
			printf("Yes\n");
            for(int i=1;i<=n-m;++i)printf("%d ",c[i]);
            printf("\n");
		}
		else printf("No\n");
		return;
	}
    else if(C==3){
        int val=0;
        for(int i=1;i<=n;++i)val^=a[i];
        if(val==b[1]){
            printf("Yes\n");
            for(int i=1;i<=n-m;++i)printf("1 ");
            printf("\n");
        }
        else printf("No\n");
        return;
    }
    printf("No\n");
}
#define fio(x) freopen(x ".in","r",stdin);freopen(x ".out","w",stdout);
int main(){
	fio("night");
	int T;rd(C),rd(T);
	for(;T;--T)Diving1();
}