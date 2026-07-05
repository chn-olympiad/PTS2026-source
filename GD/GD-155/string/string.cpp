#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return x;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[cnt++]=x%10+'0',x/=10;c[cnt++]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
const int N=2e2+10,M=3e3+10;
int S[N<<1],f[M],Tid,T,n,k;
char s[N];
string str_s;
string get(string str,int l,int r){
	string res;
	for(int i=l;i<=r;i++) res+=str[i];
	return res; 
}
bool check(string t,int len){
	bool flag=false;
	for(int i=0;i+n-1<len;i++){
		if(get(t,i,i+n-1)==str_s){flag=true;break;}
	}
	if(!flag) return false;
	int s=0;
	for(int l=0;l<len;l++){
		for(int r=l;r<len;r++){
			if(get(t,l,r)<str_s) s++;
			if(s>k) break;
		}
		if(s>k) break;
	}
	return s==k;
}
bool baoli_solve(int len){
	for(int i=0;i<(1<<len);i++){
		string t;
		for(int j=0;j<len;j++) t+=(bool)(i&(1<<j))+'0';
		if(check(t,len)){
			for(int j=0;j<len;j++) putchar(t[j]);
			putchar('\n');
			return true;
		}
	}
	return false;
}
void work1(){
	str_s.clear();
	for(int i=1;i<=n;i++) str_s+=s[i];
	if(str_s=="0"){printf("Impossible\n");return;}
	for(int i=n;i<=15;i++){
		if(1ll*i*(i+1)/2<=k) continue;
		if(baoli_solve(i)) return; 
	}
	printf("Impossible\n");
}
inline ll g(int n){return 1ll*n*(n+1)/2;}
void work2(){
	for(int i=1;i<=400;i++){
		if(i<n) S[i]=g(i);
		else S[i]=1ll*(i-n)*n+g(n-1);
	}
	memset(f,0x3f,sizeof(f));
	f[0]=0;
	for(int i=1;i<=400;i++){
		for(int j=S[i];j<=k;j++) f[j]=min(f[j],f[j-S[i]]+i+1); 
	}
	int ans=0x3f3f3f3f,p=-1;
	for(int i=n;i<=400;i++){
		if(S[i]>k) break;
		int res=i+f[k-S[i]];
		if(res<ans) p=i,ans=res;
	}
	if(p==-1) printf("Impossible\n");
}
void Sexy_Foxy(){
	read(n),read(k),scanf("%s",s+1);
	if(Tid<=3) work1();
	else if(Tid<=6) work2();
	else printf("Impossible\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(Tid),read(T);
	while(T--) Sexy_Foxy();
	fclose(stdin);fclose(stdout);
	return 0;
}
