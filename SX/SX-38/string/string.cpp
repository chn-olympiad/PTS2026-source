#include<bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
	ll ans=0;
	char c;
	while(1){
		c=getchar();
		if(c==' '||c=='\n')break;
		ans=ans*10+(c-'0');
	}
	return ans;
}
void pt0(ll x){
	for(int i=1;i<=x;i++)putchar('0');
	return ;
}
string s[52]={"0","10","1010","100","10010","1001010","1000","100010","10001010","1000100","10000"/*10*/,"1000010","100001010","10000100","1000010010","100000"/*15*/,"10000010","100001010","100000100","10000010010","1000001001010","1000000"/*21*/,"100000010","10000001010","1000000100","100000010010","10000001001010","10000000","100000010","100000001010","10000000100","1000000010010","100000001001010","100000001000","10000000100010","100000000","10000000010","1000000001010","100000000100","10000000010010","1000000001001010","1000000001000","100000000100010","10000000010001010","1000000001000100","10000000010000","1000000001000010","100000000100001010","10000000010000100"};
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll c,t;
	c=read(),t=read();
	while(t--){
		ll n,k;
		n=read(),k=read();
		ll p;
		p=read();
		if(4<=c&&c<=6){//除不尽上进位补后面，除尽全是0
			if((n+2)*(n-1)/2>k){
				cout<<"Impossible\n";
				continue;
			}
			ll x=k/(n-1);
			if(k%(n-1)!=0){
				x+=((n)/2);
				ll sn=((x*2-(n-1)+1)*(n-1))/2;
				if(sn>k){
					x--;
					sn-=n-1;
					//5000 12 416->422
				}
				ll lth=x+s[k-sn].length();
//				cout<<x<<' '<<sn<<' '<<lth<<endl;
				ll mxp=k-sn;
				for(int o=1;o<=3;o++){
					if(k-sn+o*(n-1)>50)break;
//					cout<<s[mxp+o*(n-1)].length()-o<<' '<<s[mxp].length()<<'\n';
					if(x+s[mxp+o*(n-1)].length()-o<x+s[mxp].length()){
//						cout<<"caonimab1";
						lth=x+s[k-sn+o*(n-1)].length()-o;
						x-=o;
						mxp=k-sn+o*(n-1);
//						cout<<"------------"<<mxp<<'\n';
					}
				}
//				cout<<x<<' '<<sn<<' '<<lth<<endl;
				pt0(x);
				cout<<s[mxp];
			}
			else {
				if((n-1)%2==1){
					pt0(x+(n-1)/2);
//					putchar('\n');
				}
				else {
//					cout<<'=';
					ll p=k/(n-1)+(n/2)-1;//250,8->253
//					pt0(p);
					ll sn=((p*2-(n-1)+1)*(n-1))/2;
					ll lth=p+s[k-sn].length();
//					cout<<p<<' '<<sn<<' '<<lth<<endl;
					ll mxp=k-sn;
					for(int o=1;o<=4;o++){
						if(k-sn+o*(n-1)>50)break;
						if(s[mxp+o*(n-1)].length()-o<s[mxp].length()){
							lth=p+s[k-sn+o*(n-1)].length()-o;
							p-=o;
							mxp=k-sn+o*(n-1);
						}
					}
					pt0(p);
					cout<<s[mxp];
				}
			}
			putchar('\n');
		}
	}
//	cout<<c;
	return 0;
}