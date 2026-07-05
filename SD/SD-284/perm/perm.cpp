//确定0的位置 1的位置...... 
#include"perm.h"m
//#include<iostream>
#include<vector>
//map<int,map<int,int> >mp;
//int query(int l,int r)//手动，要删 
//{
//	int wow;
//	cout<<l<<" "<<r<<"\n";
//	cin>>wow;
//	return wow;
//}废了 
void init(int c,int t)
{
	
	return ;
}
std::vector<int> perm(int n)
{
	std::vector<int> ans; 
	int a[30005],shao[30005],cnt,dui[30005],jilu[30005],jilucnt=0;
	bool bj[30005];
//	mp.clear();
	ans.clear();cnt=0;
	for(int i=0;i<n;i++){a[i]=-1;bj[i]=0;dui[i]=-1;}
	//二分找数 
	int l=0,r=n-1;
	while(l<=r)
	{
		int mid=l+r>>1;
		int zuo=query(l,mid);
		//mp[l][mid]=zuo;
		//谁>0谁就包含0 
		if(zuo>0)
		{
			r=mid-1;
		}
		else
		{
			l=mid+1;
		}
	}
	a[l]=0,dui[0]=l,bj[0]=1;
	r=l;
	for(int i=0;i<n;i++)//包含[0,i] 
	{
		if(dui[i]==-1)
		{
			for(int j=l;j<=r;j++)
				if(a[j]==-1){a[j]=i,dui[i]=j;break;}
		}
		l=std::min(l,dui[i]),r=std::max(r,dui[i]);
		if(l>r||l<0||r>n){break;}
		int maxx=0,shang=-1;
		for(int j=0;j<n;j++)
		{
			if(l<=j&&j<=r)
			{
				if(a[j]!=-1){continue;}
				int wow=query(l,r);
				if(wow>i+1)//2 (3) 0 1
				{
					int buquan=i+1;
					for(int hh=l;hh<=r;hh++)
					{
						while(dui[buquan]!=-1){buquan++;}
						if(buquan>=i+2){break;}
						if(a[hh]==-1){a[hh]=buquan++;dui[buquan-1]=hh;bj[buquan-1]=1;}
					}
				}
				continue;
			}
			if(a[j]!=-1){continue;}
			int x,y;
			if(j<l){x=j,y=r;}
			else{x=l,y=j;}
			int wow=query(x,y);
			jilu[++jilucnt]=wow;
			if(maxx>wow&&dui[wow]==-1){a[shang]=wow;bj[wow]=1;dui[wow]=shang;}
			maxx=std::max(maxx,wow);
			shang=j;
		}
		maxx=0,shang=-1;
		for(int j=n-1;j>=0;j--)
		{
			if((l<=j&&j<=r)||a[j]!=-1){continue;}
			int wow=jilu[jilucnt--];
			if(maxx>wow&&dui[wow]==-1){a[shang]=wow;bj[wow]=1;dui[wow]=shang;}
			maxx=std::max(maxx,wow);
			shang=j;
		}
	}
	for(int i=0;i<n;i++)
	{
		if(!bj[i]){shao[++cnt]=i;}
	}
	int ji=0;
	for(int i=0;i<n;i++)
	{
		if(a[i]==-1){a[i]=shao[++ji];}
		ans.push_back(a[i]);
	}
	return ans;
}

/*要删↓
int main()
{
	int x,y;
	cin>>x>>y;
	init(x,y);
	while(y--)
	{
		int n;
		cin>>n;
		vector<int> wow=perm(n);
		for(auto i:wow)
		{
			cout<<i<<" ";
		}
		cout<<"\n";
		
	}
	return 0;
}*/


/*
Day2太难了吧
上来就是两道交互题~
8:00 (总感觉洛谷月赛里有这道题?就是那个最多有一个位置不对的那道)T1:如果前面出现了比ta大的数且现在的mex第一次等于这个数,那么这个数就应该放在上一个遍历到的位置
       0的位置用二分找,需要一个已经找到的数的区间,区间内区间外分开处理 最后还没填进去的数,找个空插进去即可(不影响mex大小,因为找到数区间内的都应经处理完了) 
10：30 T1做了2h,放到grader里居然WA了,后面的题不想做了
10:45 T3菊花图...好像不会做,使用RAND之力！！！(时间种子怎么写勒着)
11:00 什么，旁边的哥们开始玩蜘蛛牌了？！ 
11：54 把后面两位倒过来有喜感
11：55 周末作业好多！语文、英语一字未动(一共就三张,不多) 
11:56 话说程序应该不公开吧,要是被看到了有点尴尬。怎么可能，这叫“考场笔记”！赛后写总结还要用
11：58 我记得洛谷好像专门有周刊盘点猎奇源文件的，如果真的能被看见，请关注@c_h_y 哦~感谢支持(*^_^*)
11:59 算了 写写T2吧 
12:00 可恶啊，左边人的嘴没停下来过，怎么带了这么多吃的？(有点感觉我在看吃播) 
12:04 555,T2前两个点不会做,要被凶了... 
12:12 一番瞎倒腾之后,想放弃做题了...(算了算,8!*8!≈1e10+) 
12:13 what can i do? 
12:13 现在程序有145行,但是"考场笔记"还没有保存,到底要不要保存?
12:14 算了,看看我的故事吧,以我为鉴,别犯一些愚蠢的错误
12:15 Buff+1:hungry(可我早晨刚吃了一个帕帕尼啊) 
12：18 擦了擦眼镜,舒服多了 
12：20 啊啊啊啊，我要回家！！！ 
12:30 一小时倒计时！(T2又算了一下,可以) 
12：31 T2为什么要弄成交互题?这不是闲的吗? 
12:45 等等 p=500 这。。。
12：49 没招了 
13:02 T2烂尾,输出n*(n-1)/2 
13:08 做完了? 
13:20 666怎么还有延迟环节? 
13:35 始终没理解"产物" 是什么 
*/
