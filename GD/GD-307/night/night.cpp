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

deque<int>q;
deque<int>opt;
int c,T,n,m,a[4046],b[4046];
bool fg;
//void out(){
//	deque<int>tp=q;
//	while(!tp.empty())cout<<tp.front()<<" ",tp.pop_front();
//	cout<<"\n"; 
//}
void dfs(int dep,int len){
	if(fg)return;
	deque<int>tp=q;//out();
	if(dep>n-m||len<2){//int id=rand();cout<<"\nID:"<<id<<" OUT:\n";out();
		for(int i=1;i<=m;i++){
//			cerr<<"ID:"<<id<<" "<<tp.front()<<" ";
			if(tp.front()!=b[i])return;
			tp.pop_front();
		}
		fg=true;
		cout<<"Yes\n";
		while(!opt.empty()){
			cout<<opt.front()<<" ";
			opt.pop_front();
		}cout<<"\n";
		return;
	}
	int now=0;
	now^=tp.front();tp.pop_front();
	now^=tp.front();tp.pop_front();
	tp.push_back(now);
	deque<int>t2=q;q=tp;opt.push_back(1);
	dfs(dep+1,len-1);
	if(fg)return;
	opt.pop_back();
	tp=q=t2;
	now=0;
	now^=tp.back();tp.pop_back();
	now^=tp.back();tp.pop_back();
	tp.push_front(now);
	t2=q;q=tp;opt.push_back(2);
	dfs(dep+1,len-1);
	if(fg)return;
	opt.pop_back();
}

int main(){
	//ios_base::sync_with_stdio(false);
	//cin.tie(0);
	//cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	freopen("night3.in","r",stdin);
//	freopen("night3.out","w",stdout);
	cin>>c>>T;
	for(int iiii=1;iiii<=T;iiii++){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		int sig=0;
		for(int i=1;i<=n;i++)sig^=a[i];
		for(int i=1;i<=m;i++)sig^=b[i];
		if(sig){
			cout<<"No\n";
			continue;
		}
		if(c>=1&&c<=2){fg=false;
			while(!q.empty())q.pop_back();
			while(!opt.empty())opt.pop_back();
			for(int i=1;i<=n;i++)q.push_back(a[i]);
			dfs(1,n);
			if(fg==false)cout<<"No\n";
		}else if(c==3||m==1){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<"\n";
		}else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<"\n";
		}
	}
	akioi;
}
/*
1 1
7 2
7 5 4 5 6 5 3
5 6

1 1
5 3
2 3 4 5 6
6 1 1

1 1
7 2
3 3 5 6 1 2 8
11 3
*/
