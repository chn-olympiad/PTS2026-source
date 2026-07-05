#include<bits/stdc++.h>
using namespace std;

struct node{
	vector<node> vec;
	node(vector<node> _vec){
		vec=_vec;
	}
	node(){}
};

struct node2{
	vector<node> vec;
	int id;
	node2(vector<node> _vec,int _id){
		vec=_vec;
		id=_id;
	}
	node2(){}
};

int c,n,m;
int ans;
vector<int> roads[100010];
vector<int> X;
bool Y[100010];
vector<node> record[100010];
vector<node2> record_all;

void check(node temp);//输出集合 
bool cmp_equal(node a,node b);//检查两个集合是否相等 
bool cmp(node a,node b);//对比两个集合谁更大，若a更大则输出true，反之则输出false
bool cmp_all(node2 a,node2 b);//排序所有节点（返回值逻辑同cmp） 
void run_in(int id,int son,int father);//塞入一个节点的所有儿子的集合 
void run1(int id,int father);//构建一棵树 
void init();//初始化 

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d %d",&c,&n);
	for (int i=1;i<=n-1;i++){
		int u,v;
		scanf("%d %d",&u,&v);
		roads[u].push_back(v);
		roads[v].push_back(u);
	}
	scanf("%d",&m);
	while (m--){
		init();
		int s,t,ox,oy,r;
		scanf("%d %d %d %d %d",&s,&t,&ox,&oy,&r);
		if (ox==0){
			X.push_back(s);
		}
		if (oy==0){
			Y[t]=true;
		}
		for (auto it1:X){
			run1(it1,0);
			
//			计算
			sort(record_all.begin(),record_all.end(),cmp_all);
			int temp=1;
//			sorted[record_all[0].id]=1;
			for (int i=1;i<int(record_all.size());i++){
				if (!cmp_equal(record_all[i].vec,record_all[i-1].vec)){
					temp=i+1;
				}
//				sorted[record_all[i].id]=temp;
				if (temp<=r){
					if (Y[record_all[i].id]==true){
						ans++;
					}
				}
			}
//			for (int i=0;i<record_all.size();i++){
//				cout<<record_all[i].id<<":"<<sorted[record_all[i].id]<<endl;
//			}
//			cout<<endl;
		}
		printf("%d\n",ans);
	}
	return 0; 
}

void check(node temp){
	printf("{");
	for (auto it:temp.vec){
		check(it);
	}
	printf("}");
}

bool cmp_equal(node a,node b){
	int lenth_a=a.vec.size();
	int lenth_b=b.vec.size();
	if (lenth_a!=lenth_b){
		return false;
	}
	for (int i=0;i<lenth_a;i++){
		if (cmp_equal(a.vec[i],b.vec[i])){
			continue;
		}
		else{
			return false;
		}
	}
	return true;
}

bool cmp(node a,node b){
	int lenth_a=a.vec.size();
	int lenth_b=b.vec.size();
	int lenth=min(lenth_a,lenth_b);
	bool ok1=true,ok2=true;
	for (int i=0;i<lenth;i++){
		if (ok1==true and cmp_equal(a.vec[i],b.vec[i])){
			continue;
		}
		else{
			ok1=false;
			if (!cmp(a.vec[i],b.vec[i])){
				ok2=false;
				break;
			}
		}
	} 
	if (ok1==true){
		if (lenth_a>lenth_b){
			return true;
		}
		else{
			return false;
		}
	}
	else{
		if (ok2==true){
			return true;
		}
		else{
			return false;
		}
	}
}

bool cmp_all(node2 a,node2 b){
	return cmp(a.vec,b.vec);
}

void run_in(int id,int son,int father){
	for (auto it:roads[son]){
		if (it!=father){
			record[id].push_back(node(record[it]));
			run_in(id,it,son);
		}
	}
}

void run1(int id,int father){
	bool ok=false;
	for (auto it:roads[id]){
		if (it!=father){
			run1(it,id);
			ok=true;
		}
	}
//	非叶子节点 
	if (ok){
		run_in(id,id,father);
		sort(record[id].begin(),record[id].end(),cmp);
	}
//	printf("%d:",id);
//	check(record[id]);
//	printf("\n");
	record_all.push_back(node2(record[id],id));
}

void init(){
	ans=0;
	memset(Y,false,sizeof(Y));
	X.clear();
	record_all.clear();
	for (int i=0;i<=10000;i++){
		record[i].clear();
	}
}
