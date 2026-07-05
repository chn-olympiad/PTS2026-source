#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
map<pair<int,int>,int> mp;
int ask(int l,int r){
	if(!mp.count({l,r}))
		mp[{l,r}]=query(l,r);
	return mp[{l,r}];
}
int C,T;
void init(int c,int t){
	C=c,T=t;
}
vector<int> perm(int n){
	mp.clear();
	vector<int> ans(n,0);
	set<int> pos;
	for(int i=0;i<n;i++)
		pos.insert(i);
	int l=0,r=n-1,mid;
	if(9<=C&&C<=10) l=r=0;
	else{
		while(l<r){
			mid=(l+r)/2;
			if(ask(l,mid)!=0)
				r=mid;
			else
				l=mid+1;
		}
	}
	pos.erase(l);
	if(11<=C&&C<=12){
		for(int i=1;i<n;i++){
			if(l>0&&ask(l-1,r)>i)
				ans[--l]=i;
			else
				ans[++r]=i;
		}
		return ans;
	}
	int nw=1,x;
	while(nw<n){
		x=ask(0,r);
		if(x>nw){
			int ll=l,p=1,lst=l;
			while(true){
				l=max(0,l-p),p++;
				x=ask(l,r);
				if(x>nw){
					l=lst;
					break;
				}
				else lst=l;
			}
			while(true){
				x=ask(--l,r);
				if(x>nw){
					int i=nw;
					auto it=pos.upper_bound(l);
					while(nw+1<x)
						ans[*it]=++nw,it++,pos.erase(prev(it));
					ans[l]=i,nw=x,pos.erase(l);
					break;
				}
			}
		}
		else{
			int rr=r,p=1,lst=r;
			while(true){
				r=min(n-1,r+p),p++;
				x=ask(l,r);
				if(x>nw){
					r=lst;
					break;
				}
				else lst=r;
			}
			while(true){
				x=ask(l,++r);
				if(x>nw){
					int i=nw;
					auto it=--pos.lower_bound(r);
					while(nw+1<x)
						ans[*it]=++nw,it--,pos.erase(next(it));
					ans[r]=i,nw=x,pos.erase(r);
					break;
				}
			}
		}
	}
	return ans;
}
/*
interactive???????
zenmeganjueshiyuanti
i know n+logn
i dont know
i know 2n+logn
its 50pts.
i know A,B
i know 3/2 n + logn
i have no thoughts
why INTERACTIVE??????????????
is randomize?
i need to find all the key points in seq
10:30
zhenbuzhidaoxieshenmele,wolianxiaozuowendoubuhuixie
wodeoishengyagujijiudaociweizhileba
haizimen,wozhenggegaoyishangxueqidoumeiyouxuewenhuake,caicaiwohaigandeshangma

now i get 62.5+eps point
i dont know!!!!!


poor english

were no strangers to love
you know the rules and so do i
a full comment? what im thinking of
you wouldnt get it from any other guys
and i just wanna tell you how im feeling
wangle
never gonna give you up
never gonna let you down
never gonna run around and desert you
never gonna make you cry
never gonna say goodbye
never gonna tell a lie and hurt you
weve been each other for so long
wangle

//freopen

#define int long long

feropen

mian

5555555qwq


you are right,but rererererererererererecall recollect recoll[ect]==recallfnjsngjjgnrg
ahahahahhhaahhahahhahahhhahaahhahahhaahhahahhhaa

yunqi quanyongzai chouka shang le
10 chou chu mmk 60 chou chu m3 ranhou shengxuan d1+d2 <150

danshi zhiqian ba 240 UP chu mika ranhou NOIP 200+

fanzheng wo de day 1 zhiyou 50+ pts bi qunian hai di
suibian kao le lalalalalalalala

whk feila whk feila whk feila whk feila whk feila whk feila whk feila whk feila whk feila whk feila whk feila 

if correct i gan get 83+-eps pts

shenmi ccf

gai liangci timian

ccf good good good good

i want to play maimai

ysk V.S. takerun

i want to play phigros

DESTRUCTION 3,2,1

dengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdengdeng

i want to play [     ]

nishuodedui,danshi

X X XXX
O O OOO

XX X XXX
OO O OOO

X X X XXX X
O O O OOO O

XX XX XXX X X
OO OO OOO O O

XXX
OOO

XXX X
OOO O

XXX XXX
OOO OOO

XXXXX
OOOOO

XXXXXXX
OOOOOOO

XXX X X
OOO O O

XX
OO

XX
OO

XX
OO

XX
OO

X
O

X
O

X
O

check it

these are my LAST (c++) code. maybe.


wode WHK ZENMEBAN AAAAAAAAAAAAAAAA

i wang to go home


 /-\ |-- ---
 | | |-/  /
 \-/ | \ ---

 /-\ |-- ---
 | | |-/  /
 \-/ | \ ---

 /-\ |-- ---
 | | |-/  /
 \-/ | \ ---

yanchi 1:40????????????

hywhywhywhywhywhywhywhywhywhywhywhywhywhywhywhyw
hywhywhywhywhywhywhywhywhywhywhywhywhywhywhywhyw
hywhywhywhywhywhywhywhywhywhywhywhywhywhywhywhyw

hyw--ywh--why

whywhywhywhywhywhywhywhy

please enter the text

finally end

--766913 WuMin4 afo--
*/