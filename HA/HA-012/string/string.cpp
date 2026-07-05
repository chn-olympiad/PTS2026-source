#include<bits/stdc++.h>
#define ll long long
#define sp putchar(' ')
#define ed putchar('\n')
using namespace std;
int c,T,n,k;
string s;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k>>s;
		if(c>=1&&c<=3){
			bool ch=0;
			for(int len=n;len<=15;len++){
				for(int con=0;con<(1<<len);con++){
					int cnt=0;bool ok=0;string t="";
					for(int i=0;i<len;i++)t+=char(((con>>i)&1)+'0');
					for(int i=0;i<len;i++){
						string sub="";
						for(int j=i;j<len;j++){
							sub+=t[j];
							if(sub==s)ok=1;
							else if(sub<s)cnt++;
						}
					}
					if(ok&&cnt==k){cout<<t<<'\n';ch=1;break;}
				}if(ch)break;
			}if(!ch)cout<<"Impossible\n";
		}else if(c>=4&&c<=6){
			if(k<(n*(n+1)/2-1)){cout<<"Impossible\n";continue;}
			string mins[2001];int len[2001];
			mins[0]="",len[0]=0;
			for(int i=1;i<=(n*(n+1)/2-1);i++)mins[i]="",len[i]=1e9;
			for(int i=1,j=0;i<n;i++){
				j+=i;
				len[j]=i,mins[j]=(mins[j-i]+"0");
			}
			for(int i=2;i<=(n*(n+1)/2-1);i++){
				for(int j=1;j<=i/2;j++){
					if(len[i-j]+len[j]+1<len[i])len[i]=len[i-j]+len[j]+1,mins[i]=(mins[i-j]+"1"+mins[j]);
				}
			}
			int cnt=0,adt=1;
			while(cnt<k){
				cout<<0;
				cnt+=adt;
				if(adt<n-1)adt++;
				if(cnt+(n*(n+1)/2-1)>k)break;
			}string tl="",tmp="";int L=1e9,rst=k-cnt;
			if(rst%(n-1)==0){
				for(int i=1;i*(n-1)<=rst;i++)cout<<0;cout<<'\n';
				continue;
			}
			for(int i=1;i*(n-1)<=rst;i++){
				tmp+="0";
				if(i+1+len[rst-i*(n-1)]<L)L=i+1+len[rst-i*(n-1)],tl=tmp+"1"+mins[rst-i*(n-1)];
			}cout<<tl<<'\n';
		}else cout<<"Impossible\n";
	}
	return 0;
}
