#ifndef __RTSERVICT_H__
#define __RTSERVICT_H__


#include "rtdef.h"



/* 已知一个结构体里面的成员的地址，反推出该结构体的首地址 */
#define rt_container_of(ptr, type, member) \
	((type*)((char*)(ptr) - (unsigned long)(&((type*)0)->member)))
			
#define rt_list_entry(node, type, member) \
    rt_container_of(node, type, member)

	
/**
  * @brief    双向循环链表操作相关函数
  * @param    l       头节点 
  * @param    n		  需要操作的节点
  */

/* 初始化链表节点 */
#define  rt_list_init(n)   					 {(n)->next = (n)->prev = (n);}



/* 链表头部插入节点 */
#define rt_list_insert_after(l,  n)			{(n)->next = (l)->next;(l)->next->prev = (n); (l)->next = (n); (n)->prev = (l);}
				
	



/* 链表尾部插入节点 */
#define rt_list_insert_before(l, n)        {(l)->prev->next = (n); (n)->prev = (l)->prev; (n)->next = (l); (l)->prev = (n);}



/* 删除链表中的一个节点 */
#define rt_list_remove(n)   {(n)->prev->next = (n)->next; (n)->next->prev = (n)->prev; (n)->next = (n)->prev = (n);}



/* 判断链表是否为空 */
#define rt_bool_t rt_list_isempty(l)   {((((l) == (l)->next) && ((l) == (l)->prev)) ? RT_TRUE : RT_FALSE) }



#endif /* __RTSERVICT_H__ */


