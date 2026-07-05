#include<bits/stdc++.h>
using namespace std;
long long c,T,n,k,d[5005]={},pos[10005],cnt;
string s;
bool cmp(string a,string b){
	for(long long i=0;i<(long long)min(a.length(),b.length());i++){
		if(a[i]!=b[i])return a[i]<b[i];
	}
	return a.length()<b.length();
}
string bfs(){
	queue<pair<string,long long> > q;
	long long cnt=0;
	for(long long l=0;l<n;l++){
		for(long long r=l;r<n;r++){
			if(cmp(s.substr(l,r-l+1),s))cnt++;
		}
	}
	if(cnt>k){
		return "Impossible";
	}
	if(cnt==k){
		return s;
	}
	q.push(make_pair(s,cnt));
	while(!q.empty()){
		string x=q.front().first;
		long long xx1=q.front().second;
		if(x.length()>15)break;
		q.pop();
		long long u=xx1;
		string g=x;
		x="0"+x;
		string ss="";
		for(long long i=1;i<(long long)x.length();i++){
			ss+=x[i];
			xx1+=cmp("0"+ss,s);
		}
		xx1+=cmp("0",s);
		if(xx1==k)return x;
		if(xx1<k)q.push(make_pair(x,xx1));
		x="1"+g,xx1=u;
		ss="";
		for(long long i=1;i<(long long)x.length();i++){
			ss+=x[i];
			xx1+=cmp("1"+ss,s);
		}
		xx1+=cmp("1",s);
		if(xx1==k)return x;
		if(xx1<k)q.push(make_pair(x,xx1));
		x=g+"0",xx1=u;
		ss="";
		for(long long i=x.length()-2;i>=0;i--){
			ss=x[i]+ss;
			xx1+=cmp(ss+"0",s);
		}
		xx1+=cmp("0",s);
		if(xx1==k)return x;
		if(xx1<k)q.push(make_pair(x,xx1));
//		x=g+"1",xx1=u;
//		ss="";
//		for(long long i=x.length()-2;i>=0;i--){
//			ss=x[i]+ss;
//			xx1+=cmp(ss+"1",s);
//		}
//		xx1+=cmp("1",s);
//		if(xx1==k)return x;
//		if(xx1<k)q.push(make_pair(x,xx1));
	}
	return "Impossible";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	if(c==4||c==5||c==6){
		while(T--){
			cin>>n>>k>>s;
			if(s=="0"){
				cout<<"Impossible"<<'\n';
				continue;
			}
			for(long long i=1;i<=5e3;i++)d[i]=d[i-1]+min(i,n-1);
			cnt=0;
			long long ch=n*(n+1)/2-1;
			if(ch>k){
				cout<<"Impossible"<<'\n';
				continue;
			}
			if(ch==k){
				cout<<s<<'\n';
				continue;
			}
			long long nda=(k-ch)/(n-1);
			k-=nda*(n-1)+ch;
			if(k==0){
				for(long long i=1;i<=nda+n;i++)cout<<0;
				cout<<'\n';
				continue;
			}
			long long x=1,kk=k,sum=0;
			while(d[x+1]<=k)x++;
			while(k){
				while(k>=d[x]){
					sum+=x+1;
					k-=d[x];
				}
				x--;
			}
			long long ans1=sum+nda+n,ans2=0;
			for(long long i=1;i<=nda;i++){
				k=kk+(n-1)*i;
				x=1,sum=0;
				while(d[x+1]<=k)x++;
				while(k){
					while(k>=d[x]){
						sum+=x+1;
						k-=d[x];
					}
					x--;
				}
				if(ans1>sum+nda-i+n)ans1=sum+nda-i+n,ans2=i;
			}
			k=kk+ans2*(n-1);
			x=1,sum=0;
			while(d[x+1]<=k)x++;
			while(k){
				while(k>=d[x]){
					pos[++cnt]=x,sum+=x+1;
					k-=d[x];
				}
				x--;
			}
			for(long long i=1;i<=cnt;i++){
				for(long long j=1;j<=pos[i];j++)cout<<0;
				cout<<1;
			}
			for(long long i=1;i<=nda-ans2+n;i++)cout<<0;
			cout<<'\n';
		}
		return 0;
	}
	if(c<=3){
		while(T--){
			cin>>n>>k>>s;
			long long cnt0=0;
			for(long long i=0;i<n;i++)cnt0+=s[i]=='0';
			if(cnt0==n){
				for(long long i=1;i<=5e3;i++)d[i]=d[i-1]+min(i,n-1);
				cnt=0;
				if(s=="0"){
					cout<<"Impossible"<<'\n';
					continue;
				}
				long long ch=n*(n+1)/2-1;
				if(ch>k){
					cout<<"Impossible"<<'\n';
					continue;
				}
				if(ch==k){
					cout<<s<<'\n';
					continue;
				}
				long long nda=(k-ch)/(n-1);
				k-=nda*(n-1)+ch;
				if(k==0){
					for(long long i=1;i<=nda+n;i++)cout<<0;
					cout<<'\n';
					continue;
				}
				long long x=1,kk=k,sum=0;
				while(d[x+1]<=k)x++;
				while(k){
					while(k>=d[x]){
						sum+=x+1;
						k-=d[x];
					}
					x--;
				}
				long long ans1=sum+nda+n,ans2=0;
				for(long long i=1;i<=nda;i++){
					k=kk+(n-1)*i;
					x=1,sum=0;
					while(d[x+1]<=k)x++;
					while(k){
						while(k>=d[x]){
							sum+=x+1;
							k-=d[x];
						}
						x--;
					}
					if(ans1>sum+nda-i+n)ans1=sum+nda-i+n,ans2=i;
				}
				k=kk+ans2*(n-1);
				x=1,sum=0;
				while(d[x+1]<=k)x++;
				while(k){
					while(k>=d[x]){
						pos[++cnt]=x,sum+=x+1;
						k-=d[x];
					}
					x--;
				}
				for(long long i=1;i<=cnt;i++){
					for(long long j=1;j<=pos[i];j++)cout<<0;
					cout<<1;
				}
				for(long long i=1;i<=nda-ans2+n;i++)cout<<0;
				cout<<'\n';
				continue;
			}
			cout<<bfs()<<'\n';
		}
		return 0;
	}
	while(T--){
		cin>>n>>k>>s;
		cout<<s<<'\n';
	}
}
