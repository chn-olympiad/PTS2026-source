#include <iostream>
#include <unordered_map>
using namespace std;
int id,n,k;string s,s3,s4;
int xy;
//s3是答案串,s是输入串,s4是内部串 
int newcnt(char c){//新来的贡献（末尾） 
	//倒着比较
	//可以直接看作一个数来比较
	s4=c;
	int ans=(s4<s);
	for (int i=s3.size()-1;i>=0;--i){
		s4=s3[i]+s4;
		ans+=(s4<s);
	}
	return ans;
}
int newcnt2(char c){//在头上加 
	s4=c;
	int ans=(s4<s);
	for (int i=0;i<s3.size();++i){
		s4+=s3[i];
		ans+=(s4<s);
	}
	return ans;
}
string ans="Impossible555555";
const int M=1<<16,K=16;
unordered_map<string,bool> m;
void dfs(string s,int val){
	if (s.size()>=ans.size()) return;
	if (m.count(s)) return;
	m[s]=1;
//	cout<<s<<"\n";
	if (val==k){
//		cout<<s<<" "<<val<<"\n";
		ans=s;return;
	}
	if (val>k) return;
	s3=s;
	int t1=newcnt2('0'),t2=newcnt2('1'),t3=newcnt('0'),t4=newcnt('1');
	dfs('0'+s,t1+val);
	dfs('1'+s,t2+val);
	dfs(s+'0',t3+val);
	dfs(s+'1',t4+val);
}
int toint(string s,int l,int r){
	int qwq=0;
	for (int i=r;i>=l;--i) qwq<<=1,qwq|=s[i]-'0';
	return qwq;
}
void solve(){
	cin >> n >> k;
	cin >> s;
	s3=s;
	if (n<=15){
		xy=0;
		for (int i=s.size()-1;i>=0;--i) xy<<=1,xy|=s[i]-'0';
		int youwentiba=0;
		m.clear();string qqq;
		for (int i=0;i<s.size();++i){
			qqq="";
			for (int j=i;j<s.size();++j){
				qqq+=s[j];
				youwentiba+=(qqq<s);
			}
		}
		ans="Impossible555555";
		dfs(s,youwentiba);
		if (ans=="Impossible555555") cout<<"Impossible\n";
		else cout<<ans<<'\n';
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	xy=12;
//	s3="1100";s="1100";
//	cout<<s3<<" "<<newcnt2('0')<<"\n";
//	s3="01100";
//	cout<<s3<<" "<<newcnt2('0')<<"\n";
//	return 0;
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;cin >> id >> T;
	for (int _=0;_<T;++_) solve();
	cout.flush();
	return 0;
}
/*
首摩卡非？
*/
/*
B性质：直接在后面加数，看1是多少，0是多少，如果超了就取1 
如果到选0的时候还是错误的，Impossible
C性质是只向单边加
n<=50，咋做都可以，有3s时间，n^5=312,500,000 
可不可以枚举左边的0的个数？ 
0 5
1 100000
0
1 100000
0
1 100000
0
1 100000
0
1 100000
0


0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 1
4 20
1100

*/