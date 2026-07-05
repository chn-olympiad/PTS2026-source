#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define N 100005
int ID,T;
int n,k,cnt,upd,len;
char s[N],t[N],ans[N];
struct Data{
	int Min,l,r,tag;
}step[N];
bool cmp(int l,int r){
	for(int i=1;i<=r-l+1;i++){
		if(t[l+i-1]<s[i]) return true;
		if(t[l+i-1]>s[i]) return false;
	}
	if(r-l+1<n) return true;
	return false;
}
bool checksub(int x){
	for(int i=1;i+n-1<=x;i++){
		int fl=0;
		for(int j=1;j<=n;j++) if(t[i+j-1]!=s[j]){fl=1;break;}
		if(!fl) return true;
	}
	return false;
}
bool checkans(int x){
	int ret=0;
	for(int i=1;i<=x;i++){
		for(int j=i;j<=x;j++){
			if(cmp(i,j)) ret++;
		}
	}
	return ((ret==k)&&(x<len));
}
void update(int x){
	len=x;
	for(int i=1;i<=len;i++) ans[i]=t[i];
}
void dfs(int x){
	if(x>n){
		if(checksub(x-1)&&checkans(x-1)) update(x-1);
	}
	if(x>15) return;
	t[x]='0';
	dfs(x+1);
	t[x]='1';
	dfs(x+1);
}
void getfir(int x){
	if(!step[x].l&&!step[x].r){
		if(x==n-1) return;
		for(int i=1;i<step[x].Min;i++,len--) s[len]='0';
		s[len--]='1';
	}
	else{
		getfir(step[x].l);
		getfir(step[x].r);
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&ID,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		if(ID>=1&&ID<=3){
			len=1e9;
			dfs(1);
			if(len==1e9){printf("Impossible\n");continue;}
			for(int i=1;i<=len;i++) printf("%c",ans[i]);
			printf("\n");	
		}
		if(ID>=4&&ID<=6){
			cnt=(1+n)*n/2-1;
			if(cnt>k||n==1){printf("Impossible\n");continue;}
			k-=cnt;
			for(int i=1;i<=k;i++) step[i].Min=1e9,step[i].l=step[i].r=0;
			for(int i=1;i<n;i++) step[(1+i)*i/2].Min=i+1;
			step[n-1].Min=1;
			for(int i=1;i<=k;i++){
				for(int j=1;j<k&&i+j<=k;j++){
					if(step[i].Min+step[j].Min<step[i+j].Min){
						step[i+j].Min=step[i].Min+step[j].Min;
						step[i+j].l=i,step[i+j].r=j;
					}
				}
			}
			len=n+step[k].Min;
			getfir(k);
			for(int i=n+1;i<=len;i++) s[i]='0';
			for(int i=1;i<=n+step[k].Min;i++) printf("%c",s[i]);
			printf("\n");
		}
	}
	return 0;
}

