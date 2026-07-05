#\
i\
n\
c\
l\
u\
d\
e\
 \
<\
b\
i\
t\
s\
/\
s\
t\
d\
c\
+\
+\
.\
h\
>
#\
d\
e\
f\
i\
n\
e\
 \
a\
k\
i\
o\
i\
 \
r\
e\
t\
u\
r\
n\
 \
0
using namespace std;

int c,T,n,k;
string s,ans,tans;
bool sml(string x,string y){
	for(int i=0;i<min(x.size(),y.size());i++){
		if(x[i]>y[i])return false;
		if(x[i]<y[i])return true;
	}
	if(x.size()<y.size())return true;
	return false;
}
bool eq(string x,string y){
	if(x.size()!=y.size())return false;
	for(int i=0;i<min(x.size(),y.size());i++)if(x[i]!=y[i])return false;
	return true;
}
void check(string now){int cnt=0;bool fg=false;
	for(int l=0;l<now.size();l++){
		string tp="";
		for(int r=l;r<now.size();r++){
			tp.push_back(now[r]);
			if(eq(tp,s))fg=true;
			else if(sml(tp,s))cnt++;
		}
	}if(cnt!=k||!fg)return;
	if(ans=="Impossible"||now.size()<ans.size())ans=now;
}
int fcheck(string now){int cnt=0;
	for(int l=0;l<now.size();l++){
		for(int r=l;r<now.size()&&r-l+1<n;r++){
			if(now[r]=='1')break;
			cnt++;
		}
	}return cnt;
}
void dfs1(string now){
	if(now.size()>15||(ans!="Impossible"&&now.size()>ans.size()))return;
	check(now);
	now.push_back('0');
	dfs1(now);
	now.pop_back();
	now.push_back('1');
	dfs1(now);
	now.pop_back();
}
void dfs2(int dep){
	if(dep>=tans.size()){//if(n==7)cerr<<tans<<" "<<fcheck(tans)<<" "<<tans.size()<<"\n";
		if(k==fcheck(tans)){
			if(ans=="Impossible")ans=tans;
		}
		return;
	}
	tans[dep]='1';
	dfs2(dep+1);
	tans[dep]='0';
	dfs2(dep+1);
}

int main(){
	//ios_base::sync_with_stdio(false);
	//cin.tie(0);
	//cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	freopen("string2.in","r",stdin);
//	freopen("string2.out","w",stdout);
	cin>>c>>T;
	for(int iiii=1;iiii<=T;iiii++){
		cin>>n>>k>>s;ans="Impossible";
		if(c>=1&&c<=3){
			dfs1("");
			cout<<ans<<"\n";
			continue;
		}else if(c>=4&&c<=6){
			tans=s;int now=(n+2)*(n-1)/2;
			while(now<k)tans.push_back('0'),now+=n-1;
			dfs2(max(n-1,(int)(tans.size()-9)));
			for(int i=1;i<=10;i++){
				if(ans=="Impossible")tans.push_back('0'),dfs2(max(n-1,(int)(tans.size()-9)));
			}
			cout<<ans<<"\n";
		}else{
			cout<<ans<<"\n";
		}
	}
	akioi;
}
/*
0 5
15 1
000100000000000
15 1
000000000001000
15 1
000001000000000
15 1
000000000000010
15 1
001000000000000
*/
