#include<bits/stdc++.h>
#define rd read()
#define ll long long
#define for_(a,b,c) for(int a=b;a<=c;++a)
#define For_(a,b,c) for(int a=b;a>=c;--a)
#define pb push_back
#define pi pair<ll,ll>
#define fs first
#define sc second
#define il inline
#define Cmax(a,b) (a=max(a,(b)))
#define Cmin(a,b) (a=min(a,(b)))
#define Cadd(a,b) (a=(a+(b))%MD)
#define Csub(a,b) (a=(a+MD-(b))%MD)
#define Cmul(a,b) (a=(a*(b))%MD)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
	int TESTID,n,m;
	const int N=3010;
	string s;
	int a[N];
	int b[N];
	il bool check(int len){
		bool GOT=0;
		for_(i,1,len-n+1){
			bool flag=1;
			for_(j,i,i+n-1){
				if(b[j]!=a[j-i+1])flag=0;
			}
			GOT|=flag;
		}
		if(!GOT)return 0;
		ll res=0;
		for_(i,1,len){
			if(res>m)return 0;
			for_(j,1,n){
				if(i+j-1>len){
					res+=len-i+1;break;
				}
				if(b[i+j-1]<a[j]){
					res+=len-i+1;break;
				}
				if(b[i+j-1]>a[j]){
					res+=j-1;break;
				}
				if(j==n)res+=j-1;
			}
		}
		return res==m;
	}
	void work_BF(){
		for_(len,1,15){
			for_(S,0,(1<<len)-1){
				for_(i,1,len){
					b[i]=(S&(1<<(i-1)))?1:0;
				}
				if(check(len)){
					for_(i,1,len)cout<<b[i];
					cout<<"\n";
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
	il ll cal(int n,int k){
		if(k>=n){
			return (2*k-n+2)*1ll*(n-1)/2;
		}
		else{
			return 1ll*k*(k+1)/2;
		}
	}
	bool f[N][N][2];
	pi pre[N][N][2];
	void work_B(){
		memset(f,0,sizeof(f));
		memset(pre,0,sizeof(pre));
		f[0][0][0]=1;
		for_(i,0,500){
			for_(c,0,m-1){
				if(!f[i][c][0]&&!f[i][c][1])continue;
				for_(j,1,500){
					if(1ll*c+cal(n,j)>m)break;
					if(i+j+1>500)break;
					for_(op,0,1){
						if(!f[i][c][op])continue;
						int cop=op;
						if(j>=n)cop=1;
						f[i+j+(i?1:0)][c+cal(n,j)][cop]|=f[i][c][op];
						pre[i+j+(i?1:0)][c+cal(n,j)][cop]={i,op};
//						cout<<n<<" "<<j<<" = "<<cal(n,j)<<"\n";
					}
				}
			}
		}
		int ans=501;
		for_(i,1,500){
			if(f[i][m][1])Cmin(ans,i);
		}
		
		if(ans==501){
			cout<<"Impossible\n";
			return;
		}
		int p=ans;int op=1;
		while(1){
			if(!p)break;
			if(pre[p][m][op].fs==0){
				for_(i,1,p)cout<<"0";
				break;
			}
			int len=p-pre[p][m][op].fs-1;
			for_(i,1,p-pre[p][m][op].fs-1)cout<<"0";
			cout<<"1";
			int nm=m-cal(n,len);
			int nop=pre[p][m][op].sc;
			int np=pre[p][m][op].fs;
			
			op=nop;
			m=nm;
			p=np;
		}
		cout<<"\n";
	}
	il ll read(){ll d=0;int f=0;char ch=getchar();while(!isdigit(ch)){if(ch=='-')f=1;ch=getchar();}while(isdigit(ch)){d=d*10+ch-'0';ch=getchar();}return f?-d:d;}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//cout<<cal(7,339)+1;
//return 0;
	TESTID=rd;
	For_(TT,rd,1){
		n=rd,m=rd;
		cin>>s;s=' '+s;
		for_(i,1,n)a[i]=s[i]-'0';
		if(TESTID<=3&&TESTID>=0){
			work_BF();
			continue;
		}
		if(TESTID<=6){
			if(n>=3){
				work_B();
				continue;
			}
			if(n==1){
				cout<<"Impossible\n";
				continue;
			}
			if(n==2){
				for_(i,1,m)cout<<"0";
				cout<<"\n";
			}
		}
	}
	
	
	
	
	
	
	
	return 0;
}
