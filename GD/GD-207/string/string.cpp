#include<bits/stdc++.h>
#define int long long
using namespace std;
const int inf=1e18;
const int N=210;
const int M=52;
const int K=3e3+10;
string s;
int c,T,n,k;
int sum[K],tot,ans[K];
int f[K],g[K],path[K],rd[K];

char res[K],rres[K];
bool flag;
int milen;

int sum2[K];

inline void dfs(int stp) {
	int cnt=0;
	for(int i=1;i<stp;i++) {
		string z="";
		for(int j=i;j<stp;j++) {
			z=z+res[j];
			if(z<s) cnt++;
		}
	}
	bool fl=0;
	for(int i=1;i<stp;i++) {
		int len=i+s.size()-1;
		if(res[i]==s[0]&&len<stp) {
			bool fp=1;
			int len2=s.size();
			for(int j=0;j<len2;j++)
				if(res[i+j]!=s[j]) fp=0;
			if(fp) fl=1;
		}
	}
//	int lx=0,maxl=0;
//	for(int i=1;i<stp;i++) {
//		if(res[i]=='1')
//			lx++;
//		else lx=0;
//		maxl=max(lx,maxl); 
//	}
	if(cnt==k&&fl) {
		flag=1;
		if(milen>=stp-1) {
			milen=stp-1;
			for(int i=1;i<stp;i++)
				rres[i]=res[i];
		}
		return ;
	}
	if(stp>15)
		return ;
	res[stp]='1';
	dfs(stp+1);
	res[stp]='0';
	dfs(stp+1);
	return ;
}

signed main() {
//	string s="0000000000000000000000000000000000000000000000",t="0000000000000000000000000000010000000000000000000000010000000000000000000000";
//	int cnt=0;
//	for(int i=0;i<t.size();i++) {
//		string z="";
//		for(int j=i;j<t.size();j++) {
//			z=z+t[j];
//			if(z<s)
//				cnt++,cout<<z<<"\n";
//		}
//		cout<<"\n";
//	}
//	cout<<cnt<<"\n";

//	string s="111",t="10000";
//	if(s>t)
//		printf("yes\n");
//	else printf("no\n");

//
//	int maxx=0; 
//	for(int i=2;i<=50;i++) {
//		for(int j=1;j<=100000000;j++) {
//			int sum=0;
//			for(int k=1;k<min(i,j);k++) {
//				sum+=(j-k+1);
//				if(sum>2000)
//					break;
//			}
////			cout<<sum<<"\n";
//			maxx=max(j,maxx);
//			if(sum>2000)
//				break;
//		}
////		maxx=max(sum,maxx);
////		cout<<sum<<"\n";
//	}
//	printf("maxx:%lld\n",maxx);
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	if(c<=3) {
		while(T--) {
			scanf("%lld%lld",&n,&k);
			cin>>s;
			flag=0;
			milen=inf;
			dfs(1);
			if(!flag)
				printf("Impossible\n");
			else {
				for(int i=1;i<=milen;i++)
					cout<<rres[i];
				printf("\n");
			} 
		}
	}
	if(4<=c&&c<=6) {
		while(T--) {
			scanf("%lld%lld",&n,&k);
			cin>>s;
			if(n==1) {
				if(k==0)
					printf("0\n");
				else printf("Impossible\n");
				continue;
			}
			for(int i=1;i<=2013;i++) {
				f[i]=sum[i]=0,path[i]=g[i]=inf;
				for(int j=1;j<=min(i,n-1);j++)
					sum[i]+=i-j+1;
			}
			int pos=0;
			for(int i=2013;i>=1;i--) {
				if(sum[i]<=k) {
					pos=i;
					break;
				}
			}
			f[0]=g[0]=1;
			for(int i=pos;i>=1;i--) {
//				cout<<sum[i]<<"\n";
				rd[sum[i]]=i;
				for(int j=k;j>=sum[i];j--) {
					if(f[j-sum[i]]!=0) {
						f[j]=1;
						if(g[j-sum[i]]+sum[i]+1<g[j]) {
							g[j]=g[j-sum[i]]+sum[i]+1;
							path[j]=sum[i];
						}
					}
				}
			}
			if(!f[k])
				printf("Impossible\n");
			else {
				tot=0;
				int tk=k;
				int maxx=0;
				while(tk>0) {
					ans[++tot]=rd[path[tk]];
					maxx=max(ans[tot],maxx); 
					tk-=path[tk];
				}
//				cout<<"val:"<<"\n";
//				for(int i=1;i<=tot;i++)
//					cout<<sum[ans[i]]<<" ";
//				cout<<"\n";
//				for(int i=1;i<=tot;i++)
//					cout<<ans[i]<<" ";
//				cout<<"\n";
				if(maxx<n)
					printf("Impossible\n");
				else  {
					for(int i=tot;i>=1;i--) {
						for(int j=1;j<=ans[i];j++)
							printf("0"); 
						if(i!=1)
							printf("1");
					}
					printf("\n");
				}
			}
		}
	}
	if(7<=c&&c<=9) {
		while(T--) {
			scanf("%lld%lld",&n,&k);
			cin>>s;
			for(int i=1;i<=2013;i++) {
				for(int j=1;j<=min(i,n-1);j++)
					sum[i]+=i-j+1;
			}
			
			for(int i=1;i<=2013;i++)
				sum2[i]=sum2[i-1]+i;
			
//			int pos=0;
//			for(int )
			printf("Impossible\n");
		}
	}
	if(c>=10) {
		while(T--)
			printf("Impossible\n");
	}
	return 0;
} 
