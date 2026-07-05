#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){char ch=getchar();int f=1;while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}ll x=0;while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}return x*f;}
inline void write(ll x){if(x<0){putchar('-');x=-x;}if(x<10){putchar(x+'0');return;}write(x/10);putchar(x%10+'0');}
int c,t;
int n,k;
string s;
string ans;
struct obj{
	int w,v;
}a[3005];
int f[3005];
int fom[3005],ys[3005];
void print1(int x){
	for(int i=1;i<=x;i++){
		putchar('0');
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();t=read();
//	cout<<t<<"\n";
	while(t--){
		n=read();k=read();
		cin>>s;
//		cout<<n<<" "<<k<<"\n"<<s<<"\n";
		if(c<=3){
			ans="";
			for(int op=n;op<=15;op++)
			for(int i=0;i<(1<<op);i++){
				string tmp="";
				for(int j=0;j<op;j++){
					if(i&(1<<j))tmp+='1';
					else tmp+='0';
				}
				bool ok=0; 
				for(int i=0;i+n-1<op;i++){
					ok=1;
					for(int j=0;j<n;j++){
						if(tmp[i+j]!=s[j]){
							ok=0;break;
						}
					}
					if(ok)break;
				}
				if(!ok)continue;
				int cnt=0;
				for(int i=0;i<op;i++){
					string h="";
					for(int j=i;j<op;j++){
						h+=tmp[j];
						if(h<s)cnt++;
					}
				}
				if(cnt==k){
					if(ans=="")ans=tmp;
					else ans=min(ans,tmp);
				}
			}
			if(ans=="")
			puts("Impossible");
			else
			cout<<ans<<"\n";
		}
		else if(c<=6){
			if(n==1){
				if(k==0){
					cout<<s<<"\n";
				}
				else
				puts("Impossible");
				continue;
			}
			ans="";
			int cnt=0;
			for(int i=1;i<=n;i++){
				for(int j=i;j<=n;j++){
					cnt++;
				}
			}
			if(cnt>k){
				puts("Impossible");
			}
			else if(cnt==k){
				cout<<s<<"\n";
			}
			else{
				int now=0,cnt=0;
				for(int i=1;now<=k;i++){
					now+=min(n-1,i);
					if(now>k)break; 
					a[++cnt].w=i;
					a[cnt].v=now;
				}
				memset(f,0x3f,sizeof f);
				memset(ys,0,sizeof ys);
				memset(fom,0,sizeof fom);
				for(int i=1;i<=cnt;i++){
					if(a[i].w<n)continue;
					f[a[i].v]=a[i].w;
					ys[a[i].v]=a[i].w;
				}
				for(int i=1;i<=cnt;i++){
					for(int j=a[i].v;j<=k;j++){
						if(f[j-a[i].v]+a[i].w+1<f[j]){
							f[j]=f[j-a[i].v]+a[i].w+1;
							fom[j]=j-a[i].v;
							ys[j]=a[i].w;
						}
					}
				}
				if(f[k]==0x3f3f3f3f){
					puts("Impossible");
				}
				else{
					now=k;
					print1(ys[now]);
					while(now!=0){
						now=fom[now];
						if(now==0)break;
						putchar('1');
						print1(ys[now]);
					}
					puts("");
				}
			}
		}
	/*	else if(c<=9){
			int cnt=0;
			for(int i=1;i<=n;i++){
				for(int j=i;j<=n;j++){
					cnt++;
				}
			}
			if(cnt>k){
				puts("Impossible");
			}
			else if(cnt==k){
				cout<<s<<"\n";
			}
			else{
				
			}
		}*/
	}
	return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/

