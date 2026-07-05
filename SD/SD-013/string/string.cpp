#include<iostream>
#include<cstring>
#include<queue>
using namespace std;
const int N=205;
const int MAX=1e7;
int c,T;
int n,k;
string s;
int a[N],t[N];
struct node_A{
	queue<int> ss;
	int len;
};
void A(){
	queue<node_A> q;
	queue<int> f,ff;
	f.push(1),ff.push(2);
	q.push({f,1}),q.push({ff,1});
	bool pdd=0;
	while(q.size()){
		queue<int> now=q.front().ss;
		int len=q.front().len;
		if(len>15) break;
		for(int i=1;i<=len;i++){
			t[i]=now.front();
			now.pop();
		}
		int sum=0;
		bool zc=0;
		for(int l=1;l<=len;l++){
			for(int r=l;r<=len;r++){
				int d=0;
				int pd=1;
				for(int i=l;i<=r;i++){
					if(t[i]==a[i-l+1]) d++;
					if(t[i]<a[i-l+1]) pd=2;
					if(t[i]>a[i-l+1]&&pd!=2) pd=0;
				}
				if(r-l+1==n&&d==n) zc=1;
				else if(pd) sum++;
			}
		}
		if(sum==k&&zc){
			pdd=1;
			for(int i=1;i<=len;i++) cout<<t[i]-1;
			cout<<"\n";
			break;
		}
		queue<int> aa=q.front().ss,bb=q.front().ss;
		aa.push(1),bb.push(2);
		q.push({aa,len+1}),q.push({bb,len+1});
		q.pop();
	}
	if(!pdd) cout<<"Impossible\n";
	return ;
}
int sum,f[55];
int minn,still,add,summ;
int ans[N],ans_l;
int gc[N];
void dfs_B(int w,int sss,int gc_l,int jian){
	if(w>still||sss>=minn) return ;
	if(w==still){
		minn=sss,ans_l=gc_l;
		for(int i=1;i<=gc_l;i++) ans[i]=gc[i];
		summ=add-jian;
		return ;
	}
	for(int i=2;i<=n;i++){
		if(w+f[i]<=still){
			gc[gc_l+1]=i;
			dfs_B(w+f[i],sss+i,gc_l+1,jian);
		}
	}
	return ;
}
void B(){
	sum=0;
	for(int i=2;i<=n;i++){
		sum+=i;
		f[i]=sum+1-i;
	}
	k-=sum;
	if(k<0){
		cout<<"Impossible\n";
		return ;
	}
	add=k/(n-1);
	still=k%(n-1);
	minn=still*2+1;
	for(int i=0;i<=n;i++){
		still+=i*(n-1);
		dfs_B(0,0-i,0,i);
	}
	for(int i=1;i<=n+summ;i++) cout<<"0";
	for(int i=1;i<=ans_l;i++){
		cout<<"1";
		for(int j=1;j<ans[i];j++) cout<<"0";
	}
	cout<<"\n";
	return ;
}
int main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		bool pd_0=1;
		for(int i=0;i<s.length();i++){
			a[i+1]=s[i]-'0'+1;
			if(a[i+1]==2) pd_0=0;
		}
		if(pd_0) B(); 
		else if(n<=15&&k<=200) A();
		else cout<<"Impossible\n";
	}
	return 0;
}
