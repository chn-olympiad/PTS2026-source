#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define pii pair<int,int>
const int mod=998244353;
int qp(int b,int e){
	int res=1;
	while(e){
		if(e&1)res=res*b%mod;
		b=b*b%mod;
		e>>=1;
	}
	return res;
}
int iv[5010];
void init(){
	iv[1]=1;
	for(int i=2;i<=5000;i++){
		iv[i]=qp(i,mod-2);
	}
}
int inv(int x){
	if(x<=5000)return iv[x];
	return qp(x,mod-2);
}
int check(string s1,string s,int l1,int l){
	int ct=0;
	for(int i=0;i<l1;i++){
		for(int j=i;j<l1;j++){
			if(s1.substr(i,j-i+1)<s)ct++;
			else break;
		}
	}
	return ct;
}
int cid;
int n,k;
string s;
int di[2010],la[2010];
int tr[110];
void work(){
	cin>>n>>k>>s;
	if(s=="0"){
		cout<<"Impossible\n";
		return;
	}
	if(cid>=1&&cid<=3){
		string s1,s2;
		for(int len=0;len<=15-n;len++){
			for(int l=0;l<=len;l++){
				int r=len-l;
				for(int x=0;x<(1<<l);x++){
					s1.resize(l);
					for(int i=0;i<l;i++){s1[i]=((x>>i)&1)+'0';}
//					if(l==0)cout<<s1<<":"<<l<<"\n";
//						cout<<l<<","<<r<<"\n";
					for(int y=0;y<(1<<r);y++){
						s2.resize(r);
						for(int i=0;i<r;i++)s2[i]=((y>>i)&1)+'0';
//						if(r==1)cout<<s2<<":"<<r<<"\n";
						string ss=s1+s+s2;
//						cout<<ss<<","<<s<<","<<l+n+r<<','<<n<<"\n";
//						cout<<"check "<<s1.size()<<"\n";
						if(check(ss,s,l+n+r,n)==k){
							cout<<ss<<"\n";
							return;
						}
//						int ct=0;
//						for(int i=0;i<l+n+r;i++){
//							for(int j=i;j<l+n+r;j++){
//								if(s1.substr(i,j-i+1)<s)ct++;
//							}
//						}
//						if(ct==k){
//							cout<<s1<<"\n";
//							return;
//						}
					}
				}
			}
			
		}
		cout<<"Impossible\n";
		return;
	}else if(cid>=4&&cid<=6){
		if(k<(n+2)*(n-1)/2){
			cout<<"Impossible\n";
			return;
		}
		if(k==(n+2)*(n-1)/2){
			cout<<s<<"\n";
			return;
		}
		int d=k-(n+2)*(n-1)/2;
		if(d%(n-1)==0){
			int dd=d/(n-1);
			while(dd--)s.push_back('0');
			cout<<s<<"\n";
			return;
		}
		memset(di,0x3f,sizeof(di));
		memset(la,0,sizeof(la));
		int m=0;
		if((n-1)%2==0){
			m=n-1;
			tr[1]=0;
			for(int i=1;i<=m;i++){
				
				tr[i+1]=tr[i]+i;
			}
			tr[1]=n-1;
		}else{
			m=2*n-3;
			tr[1]=0;
			for(int i=1;i<=m;i++){
				tr[i+1]=tr[i]+i;
			}
			tr[1]=n-1;
		}
		di[0]=0;
		for(int i=0;i<d;i++){
			for(int j=1;j<=m;j++){
				if(i+tr[j]>d)continue;
				if(di[i+tr[j]]>di[i]+j){
					di[i+tr[j]]=di[i]+j;
					la[i+tr[j]]=j;
				}
			}
		}
		if(la[d]==0){
			cout<<"Impossible\n";
			return;
		}
		int x=d;
		vi a;
		while(x){
			a.push_back(la[x]);
			x-=tr[la[x]];
		}
		sort(a.begin(),a.end());
		for(auto x:a){
			if(x==1)s+='0';
			else{
				s+='1';
				for(int y=x-1;y;y--){
					s+='0';
				}
			}
		}
		cout<<s<<"\n";
		return;
	}else if(cid>=7&&cid<=9){
		if(k<(n+2)*(n-1)/2){
			cout<<"Impossible\n";
			return;
		}
		if(k==(n+2)*(n-1)/2){
			cout<<s<<"\n";
			return;
		}
		int d=k-(n+2)*(n-1)/2;
		if(d%(n-1)==0){
			int dd=d/(n-1);
			while(dd--)s.push_back('1');
			cout<<s<<"\n";
			return;
		}
	}else if(cid>=10&&cid<=12){
		
	}
	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
//	cout<<check("10","1",2,1);
//	cout<<67*inv(112)%mod<<"\n";
//	cout<<15*inv(56)%mod<<"\n";
//	cout<<15*inv(112)%mod<<"\n";
	int t;
	cin>>cid>>t;
	while(t--)work();
}
/*
0101 101
 1
  0 
   1
 10
  01
0
01
010
0101
*/
