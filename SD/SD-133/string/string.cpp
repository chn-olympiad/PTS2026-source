/*
8:30：开考。考官写密码的时候还少写了一个叹号
9:??：外面一阵红光，好像有东西着火了。
10:16：写诗 
唧唧复唧唧，考生打省选。不闻键盘声，唯闻 OIer 叹息。
问其何所思，问其何所忆。其亦无所思，其亦无所忆。
昨日见通告，省队大点兵。试题十二页，页页紫黑题。
脑里无算法，D S 皆忘空。愿为终局战，从此上省选。
蓝书学知识，洛谷刷难题。C F 打比赛，A T 练思维。
旦辞故土去，暮宿候车间。不闻键盘敲击声，但闻检票提示鸣溅溅。
旦辞酒店去，暮宿考场边。不问鼠标滚轮声，但闻试题难度紫黑黑。
万里 C S P，关山 NOIP 。朔气传金柝，屏幕映鼠标。
选手皆退役，壮士进省队。归来见教练，教练坐名堂。
A C 十二题，赏赐 N O I。选手不用 AK IOI，愿拿金银牌，
送儿还 whk。老师闻生来，出室相扶将。同学闻朋来，
当户理上号。清北闻汝来，磨刀霍霍向对方。开我教室门，
坐我机房位。忘我 OI 法，学我文化课。抬头数理化，
低头史政地。出门看同学，同学皆惊忙。同行十二年，
不知选手是 whker。OIer 写代码，whker 理试卷。双 er 傍地走，
安能辩我是 OI? 

CSP-S2025 SD-S00250 的 CSP 之歌也是我写的，真没想到我还能打到省选。 
10:25：反正初一，在考场把一整袋子的零食吃了。
10:30：打算打打暴力
12:21：差不多了。剩下时间打打特殊性质。 
*/
#include<bits/stdc++.h>
using namespace std;
int cas,T;
string s;
int n,k;
namespace bf{
	int i=1;
	string b="";
	bool flag=false;
	void dfs(int now){
	//	cout<<i<<'\n';
		if (flag){
			return;
		}
		if (now==i+1){
			if (b.find(s)==string::npos) return;
			int tem=0;
			for (int l=1; l<=i; l++){
				string t=""; 
				for (int r=0; r<=i-l; r++){
					t+=b[l+r];
			//		cout<<t<<'\n';
					if (t<s){
						tem++;
						if (tem>k){
							goto ed;
						}
					}
				}
			}
			if (tem==k){
				cout<<b.substr(1)<<'\n';
				flag=true;	
			}
			ed:;
			return ;
		}
		b.push_back('0');
		dfs(now+1);
		b.pop_back();
		b.push_back('1');
		dfs(now+1);
		b.pop_back();
	}
	void f(){
		for (i=1; i<=15; i++){
		//	cout<<i;
			flag=false;
			b="#";
			dfs(1);
			if (flag==true){
				return ;
			}
		}
		cout<<"Impossible\n";
	}
};
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin>>cas>>T;
	while (T--){
		cin>>n>>k;
		cin>>s;
		if (cas>=0&&cas<=3){
			bf::f(); 
		}
		if (cas>=4&&cas<=6){
			string ans="";
			int t=(2+n)*(n-1)/2;
			if (t>k){
				cout<<"Impossible\n";
				continue;
			}
			else if (t==k){
				cout<<s<<'\n';
				continue;
			}
			int x=n;
			int need=0;
			for (int i=1; i<n; i++) ans.push_back('0');
			for (x=n; ; x++){
				int t=(x-n+2+x)*(n-1)/2;
			//	cerr<<t<<'\n';
				if (t>k){
					break;
				}
				ans.push_back('0');
				if (t==k){
					cout<<ans<<'\n';
					goto ed2;
				}
			}
			x--;
			need=k-((x-n+2+x)*(n-1)/2);
//			cerr<<((x-n+2+x)*(n-1)/2)<<' '<<x<<'\n';
			ans.push_back('1');
			while (need>0){
			//	cout<<need<<'\n';
				for (x=1; ; x++){
//					int t=(x-min(x,n)+2+x)*(n-1)/2;
					int t=(1+min(x,n))*(min(x,n-1))/2;
					if (t>need){
						break;
					}
					ans.push_back('0');
					if (t==need){
						cout<<ans<<'\n';
						goto ed2;
					}
				}
				x--;
				need=need-(1+min(x,n))*(min(x,n-1))/2;
				ans.push_back('1');
			}
			cout<<ans<<'\n';
			ed2:;
		}
	}
	return 0;
}

