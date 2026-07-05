#include<iostream>
#include<deque>


constexpr int MAXN=250+7;

int N,M;
int val[MAXN],tar[MAXN];
int path[MAXN];
bool dfs(std::deque<int>val,int len)
{
	if(len==M){
		for(int i=0;i<len;i++)
			if(val[i]!=tar[i])
				return false;
		return true;
	}
	int tmp1=val.back();val.pop_back();
	int tmp2=val.back();val.pop_back();
	val.push_front(val[len-1]^val[len-2]);
	if(dfs(val,len-1)){
		path[N-len]=1;
		return true;
	}
	val.push_back(tmp2);
	val.push_back(tmp1);
	val.pop_front();
	val.push_back(val[0]^val[1]);
	val.pop_front();
	val.pop_front();
	if(dfs(val,len-1)){
		path[N-len]=2;
		return true;
	}
	return false;
}

void slove(int c)
{
	std::cin>>N>>M;
	for(int i=0;i<N;i++)
		std::cin>>val[i];
	for(int i=0;i<M;i++)
		std::cin>>tar[i];
	
	if(N<=16){
		std::deque<int> tmp;
		for(int i=0;i<N;i++)
			tmp.push_back(val[i]);
		bool ret=dfs(tmp,N);
		puts(ret?"Yes":"No");
		if(ret){
			for(int i=0;i<N-M;i++)
				printf("%d ",path[i]);
			puts("");
		}
	}
}

int main()
{
    std::cin.sync_with_stdio(false);
    std::cin.tie(nullptr);

    int c,t;std::cin>>c>>t;
    while(t--) slove(c);

    return 0;
}
