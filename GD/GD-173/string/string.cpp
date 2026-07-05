#include<bits/stdc++.h>
using namespace std;
namespace IO{
	template<typename T>void read(T &x){
	short f=1;x=0;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();x*=f;return;}
	template<typename T>void out_(T x){if(x>9) out_(x/10);putchar(x%10+'0');return;}
	template<typename T>
	void out(T x){if(x<0) putchar('-'),x=-x;out_(x),putchar(' ');return;}
	void endl(){putchar('\n');return;}
}using namespace IO;
const int N=205;
int c,T,n,k;
string a;
bool solB(){
	for(int i=0;i<(int)a.size();i++)
		if(a[i]!='0') return 0;
	return 1; 
}
bool solC(){
	for(int i=0;i<(int)a.size();i++)
		if(a[i]!='1') return 0;
	return 1; 
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c),read(T);
	while(T--){
		read(n),read(k);
		cin>>a;
		if(n<=15){
			bool did=0;
			for(int len=1;len<=15;len++){
				bool flag=0;
				for(int s=0;s<(1<<len);s++){
					int res=0,ex=0;
					for(int i=1;i<=len;i++){
						string now="";
						for(int j=i;j<=len;j++){
							if((s>>(j-1))&1) now+='1';
							else now+='0';
							if(now<a) res++;
							if(now==a) ex=1;
						}
					}
					if(res==k&&ex){
						flag=1;
						for(int i=0;i<len;i++)
							if((s>>i)&1) out_(1);
							else out_(0);
						endl();
						break;
					}
				}
				if(flag){
					did=1;
					break;
				}
			}
			if(did==0) printf("Impossible\n");
		}
		else if(solB()){
			string ans="";
			int minlen=1e8;
			for(int len=1;len<=10;len++){
				for(int i=0;i<(1<<len);i++){
					string now="";
					for(int j=0;j<len;j++) 
						if((i>>j)&1) now+="1";
						else now+="0";
					int ls=0,res=0,maxn=0,fo=0;
					for(int j=now.size()-1;j>=0;j--){
						if(now[j]=='1') break;
						ls++;
					} 
					for(int l=0;l<(int)now.size();l++)
						for(int r=l;r<(int)now.size()&&now[r]!='1';r++)
							if(r-l+1<n) res++,fo++;
					for(int l=0;l<(int)now.size();l++)
						for(int r=l;r<(int)now.size()&&now[r]!='1';r++)
							maxn=max(maxn,r-l+1);
					maxn=max(maxn,ls);
					while(res<k){
						int val=0;
						if(ls+1<n) val=ls+1;
						else if(ls+1==n) val=ls;
						else val=n-1;
						now+="0";
						res+=val;
						ls++;
						maxn=max(maxn,ls);
					}					
					if(maxn>=n&&res==k&&(int)now.size()<minlen){
						minlen=now.size();
						ans=now;
					}
				}
			}
			if(minlen==1e8) printf("Impossible\n");
			else cout<<ans<<endl;
		}
		else if(solC()){
			string ans="";
			int minlen=1e8;
			for(int A=0;A<=60;A++){
				if(A>=minlen) break;
				for(int B=0;A+B<=70;B++){
					if(A+B>=minlen) break;
					for(int C=0;C<=10&&A+B+C<=70;C++){
						if(A+B+C>=minlen) break;
						for(int D=0;D<=5&&A+B+C+D<=70;D++){
							if(A+B+C+D>=minlen) break;
							int tmp=A+B+C+D;
							if(tmp*(tmp+1)/2<k) continue;
							string now="";
							for(int i=1;i<=A;i++) now+="0";
							for(int i=1;i<=B;i++) now+="1";
							for(int i=1;i<=C;i++) now+="0";
							for(int i=1;i<=D;i++) now+="1";
							int flag=0,ex=0;
							for(int l=0;l<(int)now.size();l++){
								string tmp="";
								for(int r=l;r<(int)now.size();r++){
									tmp+=now[r];
									if(tmp==a) ex=1;
									if(tmp<a) flag++;
								}
							}
							if(flag==k&&ex){
								minlen=A+B+C+D;
								ans=now;
							}
							now="";
							for(int i=1;i<=A;i++) now+="1";
							for(int i=1;i<=B;i++) now+="0";
							for(int i=1;i<=C;i++) now+="1";
							for(int i=1;i<=D;i++) now+="0";
							flag=0,ex=0;
							for(int l=0;l<(int)now.size();l++){
								string tmp="";
								for(int r=l;r<(int)now.size();r++){
									tmp+=now[r];
									if(tmp==a) ex=1;
									if(tmp<a) flag++;
								}
							}
							if(flag==k&&ex){
								minlen=A+B+C+D;
								ans=now;
							}
						}
					}
				}
			}
			if(minlen==1e8) printf("Impossible\n");
			else cout<<ans<<endl;
		}
		else{
			string ans="";
			int minlen=1e8;
			for(int len=1;len<=15;len++){
				for(int i=0;i<(1<<len);i++){
					string now="";
					for(int j=0;j<len;j++) 
						if((i>>j)&1) now+="1";
						else now+="0";
					int ls=0,res=0,maxn=0,fo=0;
					for(int j=now.size()-1;j>=0;j--){
						if(now[j]=='1') break;
						ls++;
					} 
					for(int l=0;l<(int)now.size();l++)
						for(int r=l;r<(int)now.size()&&now[r]!='1';r++)
							if(r-l+1<n) res++,fo++;
					for(int l=0;l<(int)now.size();l++)
						for(int r=l;r<(int)now.size()&&now[r]!='1';r++)
							maxn=max(maxn,r-l+1);
					maxn=max(maxn,ls);
					while(res<k){
						int val=0;
						if(ls+1<n) val=ls+1;
						else if(ls+1==n) val=ls;
						else val=n-1;
						now+="0";
						res+=val;
						ls++;
						maxn=max(maxn,ls);
					}					
					if(maxn>=n&&res==k&&(int)now.size()<minlen){
						minlen=now.size();
						ans=now;
					}
				}
			}
			if(minlen==1e8) printf("Impossible\n");
			else cout<<ans<<endl;
		}
	}
	return 0;
}

