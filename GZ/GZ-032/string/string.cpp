//GZ-032 ¹óÑôÒ»ÖÐ Ñî¾ûº­
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,T;
int n,k,m,a[N],cnt,b[N],ansa=INT_MAX;
bool flaga;
void workb(){
	int s=(n+2)*(n-1)/2;
	k-=s;
	if(k<0){
		cout<<"Impossible"<<endl;
		return ;
	}
	int ss=k/(n-1),sk=k,scnt=n,ans=INT_MAX,ansx=0,ls;
	cnt=n;
	for(int i=0;i<=ss;i++){
		k=sk-i*(n-1);
		cnt=n;
		cnt+=i;
		ls=n-2;
		while(k){
			++cnt;
			for(int j=ls;j>=1;j--){
				if((j+1)*j/2<=k){
					k-=(j+1)*j/2;
					ls=j;
					cnt+=j;
					break;
				}
			}
		}
		if(cnt<ans)
			ans=cnt,ansx=i;
	}
	k=sk-ansx*(n-1);
	cnt=n;
	cnt+=ansx;
	ls=n-2;
	while(k){
		a[++cnt]=1;
		for(int i=ls;i>=1;i--){
			if((i+1)*i/2<=k){
				k-=(i+1)*i/2;
				ls=i;
				cnt+=i;
				break;
			}
		}
	}
	for(int i=1;i<=cnt;i++)	cout<<a[i];
	cout<<endl;
}
void workc(){
	int s=(n+2)*(n-1)/2;
	k-=s;
	if(k<0){
		cout<<"Impossible"<<endl;
		return ;
	}
	int anss=INT_MAX,ans1,ans2;
	int res=0;
	for(int res=0;res<=k/n;res++){
		if((k+s)%n==0){
			int p=(k+s)/n-s;
			if(p+s<anss){
				ans1=s;
				ans2=p;
				anss=p+s;
			}
		}
	}
	if(anss==INT_MAX){
		cout<<"Impossible"<<endl;
		return ;
	}
	for(int i=1;i<=n;i++)	cout<<a[i];
	for(int i=1;i<=ans1;i++)	cout<<1;
	for(int i=1;i<=ans2;i++)	cout<<0;
	cout<<endl;
//	int ss=k/(n-1),sk=k,scnt=n,ans=INT_MAX,ansx=0,ls;
//	cnt=n;
//	for(int i=0;i<=ss;i++){
//		k=sk-i*(n-1);
//		cnt=n;
//		cnt+=i;
//		ls=n-2;
//		while(k){
//			++cnt;
//			for(int j=ls;j>=1;j--){
//				if((j+1)*j/2<=k){
//					k-=(j+1)*j/2;
//					ls=j;
//					cnt+=j;
//					break;
//				}
//			}
//		}
//		if(cnt<ans)
//			ans=cnt,ansx=i;
//	}
//	k=sk-ansx*(n-1);
//	cnt=n;
//	cnt+=ansx;
//	ls=n-2;
//	while(k){
//		a[++cnt]=1;
//		for(int i=ls;i>=1;i--){
//			if((i+1)*i/2<=k){
//				k-=(i+1)*i/2;
//				ls=i;
//				cnt+=i;
//				break;
//			}
//		}
//	}
//	for(int i=1;i<=cnt;i++)	cout<<a[i];
//	cout<<endl;
}
bool check(int ln){
	int sum=0;
	for(int l=1;l<=ln;l++)
		for(int r=l;r<=ln;r++){
			int t=1;
			for(int i=l,j=1;i<=r && j<=n;i++,j++){
				if(b[i]<a[j]){
					t=2;
					sum++;
					break;
				}
				if(b[i]>a[j]){
					t=0;
					break;
				}
			}
			if(t==1 && r-l+1<n)	sum++;
		}
	bool f=0;
	for(int l=1;l<=ln;l++)
		for(int r=l;r<=ln;r++){
			if(r-l+1!=n)	continue;
			bool t=1;
			for(int i=l,j=1;i<=r && j<=n;i++,j++)
				if(b[i]!=a[j]){
					t=0;
					break;
				}
			if(t){
				f=1;
				break;
			}
		}
	return ((sum==k) && f);
}

void dfs(int x){
	if(x>n)
		if(check(x-1)){
			ansa=min(ansa,x-1);
		}
	if(x>15)	return ;
	b[x]=0;
	dfs(x+1);
	b[x]=1;
	dfs(x+1);
}
void dfss(int x){
	if(x>n)
		if(check(x-1) && x-1==ansa){
			flaga=1;
			for(int i=1;i<x;i++)	cout<<b[i];
			cout<<endl;
			return ;
		}
	if(x>15)	return ;
	b[x]=0;
	dfss(x+1);
	if(flaga)	return ;
	b[x]=1;
	dfss(x+1);
}
void worka(){
	flaga=0;
	ansa=INT_MAX;
	dfs(1);
	if(ansa==INT_MAX){
		cout<<"Impossible"<<endl;
		return ;
	}
	dfss(1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout); 
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		string sc;
		cin>>sc;
		for(int i=0;i<n;i++)	a[i+1]=sc[i]-'0';
		if(c<=3)	worka();
		if(4<=c && c<=6)	workb();
		if(7<=c && c<=9)	workc();
	}
    return 0;
}

