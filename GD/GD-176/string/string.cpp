#include<bits/stdc++.h>
#define int unsigned
using namespace std;
int c,_,n,k,a,b,q;
string s,t,r;
//struct SAM{
//	int c=1,l=1;
//	struct A{int f,l,c[2];}a[];
//	void insert(bool x){
//		int j,k,i=l;
//		w[l=++c]=1;
//		for(f[l].l=f[i].l+1;i&&a[i].c[x];i=a[i].f)a[i].c[x]=l;
//		if(!i)a[i].f=1;
//		else if(a[a[i].c[x]].l==a[i].l+1)a[l].f=a[i].c[x];
//		else{
//			a[k=++c]=a[i];
//			for(a[j=a[i].c[x]].f=a[l].f=k;a[i].c[x]==j;i=a[i].f)a[i].c[x]=k;
//		}
//	}
//};
int count(string t){
	int i,j,c=0;
	for(i=0;i<t.size();i++){
		for(j=i;j<t.size()&&j-i<s.size();j++){
			if(s[j-i]<t[j])break;
			if(s[j-i]>t[j]){
				c+=t.size()-j;
				break;
			}
			if(j-i+1<s.size())c++;
		}
	}
	return c;
}
//int count(string t){
//	int i,j,c=0;
//	for(i=0;i<t.size();i++){
//		for(j=i;j<t.size();j++){
//			if(t.substr(i,j-i+1)<s)c++;
//		}
//	}
//	return c;
//}
void f(string x){
	b=count(x);
	if(a>k||b<=k&&b>a){
		a=b;
		r=x;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	srand(time(0));
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>_;
	while(_--){
		cin>>n>>k>>s;
		q=count(s);
		if(q==k){
			cout<<s<<'\n';
			continue;
		}
		if(s=="0"&&k){
			cout<<"Impossible\n";
			continue;
		}
		t=s;
		while(1){
			a=k+1;
			f("0"+t);
			f("1"+t);
			f(t+"0");
			f(t+"1");
			f("00"+t);
			f("01"+t);
			f("10"+t);
			f("11"+t);
			f(t+"00");
			f(t+"01");
			f(t+"10");
			f(t+"11");
			f("000"+t);
			f("001"+t);
			f("010"+t);
			f("011"+t);
			f("100"+t);
			f("101"+t);
			f("110"+t);
			f("111"+t);
			f(t+"000");
			f(t+"001");
			f(t+"010");
			f(t+"011");
			f(t+"100");
			f(t+"101");
			f(t+"110");
			f(t+"111");
			f("0000"+t);
			f("0001"+t);
			f("0010"+t);
			f("0011"+t);
			f("0100"+t);
			f("0101"+t);
			f("0110"+t);
			f("0111"+t);
			f(t+"1000");
			f(t+"1001");
			f(t+"1010");
			f(t+"1011");
			f(t+"1100");
			f(t+"1101");
			f(t+"1110");
			f(t+"1111");
//			f("00000"+t);
//			f("00001"+t);
//			f("00010"+t);
//			f("00011"+t);
//			f("00100"+t);
//			f("00101"+t);
//			f("00110"+t);
//			f("00111"+t);
//			f("10000"+t);
//			f("10001"+t);
//			f("10010"+t);
//			f("10011"+t);
//			f("10100"+t);
//			f("10101"+t);
//			f("10110"+t);
//			f("10111"+t);
//			f(t+"01000");
//			f(t+"01001");
//			f(t+"01010");
//			f(t+"01011");
//			f(t+"01100");
//			f(t+"01101");
//			f(t+"01110");
//			f(t+"01111");
//			f(t+"11000");
//			f(t+"11001");
//			f(t+"11010");
//			f(t+"11011");
//			f(t+"11100");
//			f(t+"11101");
//			f(t+"11110");
//			f(t+"11111");
			if(a>k||a==q)goto g;
			if(a==k)break;
			t=r;
			q=a;
		}
		cout<<r<<'\n';
		continue;
		g:cout<<"Impossible\n";
	}
	return 0;
}
/*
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
*/
