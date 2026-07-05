#include<bits/stdc++.h>
#define ll long long
using namespace std;

int main(){
	
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout); 
	
	cout<<"meaw~";
	
	return 0;
}

/*

luogu: 卡帕瓦_KAPawa
QQ: 1706872443

我加个 NTT 吧

inline void NTT(ll a[],ll n,ll type){

	for(int i=0;i<n;i++) if(i<order[i]) swap(a[i],a[order[i]]);
	
	for(int mid=1;mid<=(n>>1);mid<<=1){
	
		ll len=mid<<1;
		ll Wn=ksm(type==1?G:Gi,(mod-1)/len,mod);
		
		for(int l=0;l<n;l+=len){
		
			ll w=1;
			for(int p=0;p<mid;p++,w=w*Wn%mod){
			
				ll le=l+p,ri=l+p+mid;
				ll X=a[le],Y=w*a[ri]%mod;
				
				a[le]=(X+Y)%mod,a[ri]=(X+Y+mod)%mod;
			}
		}
	}
	
	if(type==-1){
	
		ll invn=ksm(n,mod-2,mod);
		for(int i=0;i<n;i++) a[i]=a[i]*invn%mod;
	}

	return;
} 

不知道写的对不对
已经不知天地为何物了...
还有 20 min

什么？！！
延迟 15min？！！
饿死猫了...
本来以为熬到头了结果还有 15min
这都啥啊... 
我将获得 0+0+0+0+0+0=0pts 的好成绩吗

哦哦想起来了样例出锅了
幸好我后两道题看都没看哈哈哈。
果然拜图灵还是有用的
/bx /bx /bx /bx /bx /bx
有点慌了
感觉这个 100pts 真是同级人均水平
果然还是我太弱了啊
求进队方法/bx
高一也不知道能不能全力搞 OI
河北啊...
罪大恶极啊...
又不知道说啥了但是又闲的没事
哦草我忘了 dinic 怎么写了
写首诗吧

咕咕嘎嘎！！！
咕咕嘎嘎！！！
咕~咕~嘎~嘎~
咕咕嘎嘎！！？！ 

好诗。
哦对了我给你们看看我的 T1 对拍程序（IO 交互版造福后人）

#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=50050;

ll n,Pos[N],cnt;
vector<ll> out(N+2);
mt19937 ra(time(0));

inline void init(ll &n){
	
	n=10,cnt=0;
	for(int i=1;i<=n;i++) out[i]=i-1;
	
	for(int i=1;i<=100;i++){
		
		ll l=ra()%n+1,r=ra()%n+1;
		swap(out[l],out[r]);
	}
	
	return;
}

bitset<N> b;

inline ll query(ll l,ll r,vector<ll> out){
	
	b.reset();
	ll ans=0;
	for(int i=l;i<=r;i++){
		
		b.set(out[i]);
		while(b[ans]) ans++;
	}
	
	return ans;
}

inline bool check(vector<ll> ans){
	
	ll pos=0;
	for(int i=1;i<=n;i++){
		
		if(ans[i]==0&&out[i]==0){
			
			pos=i;
			break;
		}
		else if(ans[i]==0||out[i]==0) return false;
	}
	
	for(int i=1;i<=pos;i++){
		
		for(int j=1;j<=pos;j++){
			
			if(query(i,j,ans)!=query(i,j,out)) return false;
		}
	}
	
	return true;
}

int main(){
	
	srand(time(0));
	
	ll t=10000;
	while(t--){
		
		ll op=0,pos0=0;
		set<ll> s,spos;
		vector<ll> ans(N+2);
		bitset<N> vis;
		
		memset(Pos,0,sizeof Pos);
		
		init(n);
		for(int i=0;i<n;i++){
			
			s.insert(i);
			spos.insert(i+1);
		}
		
		ll last=0x3f3f3f3f;
		for(int i=2;i<=n;i++){
			
			op=query(i,n,out),cnt++;
			
			if(op<last){
				
				vis[i-1]=true;
				ans[i-1]=op;
				Pos[op]=i-1;
				s.erase(op);
				spos.erase(i-1);
			}
			
			last=op;
			
			if(op==0){
				
				pos0=i-1;
				break;
			}
		}
		
		if(!pos0){
			
			pos0=n;
			vis[n]=true;
			Pos[0]=n;
			s.erase(0);
			spos.erase(n);
		}
		
		last=0x3f3f3f3f;
		for(int i=n-1;i>=pos0;i--){
			
			op=query(1,i,out),cnt++;
			
			if(op<last){
				
				vis[i+1]=true;
				ans[i+1]=op;
				Pos[op]=i+1;
				s.erase(op);
				spos.erase(i+1);
			}
			
			last=op;
		}
		
		ll mnpos=min(Pos[0],Pos[1]),mxpos=max(Pos[0],Pos[1]);
		for(int i=2;i<n;i++){
			
			if(Pos[i]){
				
				mnpos=min(mnpos,Pos[i]);
				mxpos=max(mxpos,Pos[i]);
				continue;
			}
			
			ll l=mnpos,r=mxpos;
			if(l>r) swap(l,r);
			
			if(!l||!r) continue;
			
			auto it=spos.lower_bound(l);
			
			if(it==spos.end()) continue;
			if(*it>r) continue;
			
			ll k=*it;
			vis[k]=true;
			ans[k]=i;
			Pos[i]=k;
			s.erase(i);
			spos.erase(k);
			
			mnpos=min(mnpos,Pos[i]);
			mxpos=max(mxpos,Pos[i]);
		}
		
		for(int i=1;i<=n;i++){
			
			if(!vis[i]){
				
				ans[i]=*s.begin();
				s.erase(*s.begin());
			}
		}
		
		if(check(ans)) cout<<"YES!!!!!!!:"<<cnt<<'\n';
		else{
			
			cout<<"NOOOOOOO!!!!!\n";
			cout<<"Should be:\n";
			for(int i=1;i<=n;i++) cout<<out[i]<<' ';
			cout<<'\n';
			cout<<"KAPawa says:\n";
			for(int i=1;i<=n;i++) cout<<ans[i]<<' ';
			cout<<'\n';
			
			break;
		}	
	}
	
	return 0;
}

就是检查方法太逆天了导致数据完全随机的话只能跑到 100（）
不过其实 100 够了
这个也好检查
感觉我的思路挺猎奇的（bushi

还有最后 10min
好欸！！！
猫要吃饭饭
一会上车直接睡（
借个同学的耳机听 QQ 去了（
我真觉得 QQ 挺好听的喵 
前天来的时候一边睡觉一边听听了一路
好舒服喵
哦齁齁齁齁齁齁齁齁

最后检查一遍1文件夹跑路了
很有趣很惬意的省选之旅
希望明年能更有趣
（其实进队了才有趣） 

*/
