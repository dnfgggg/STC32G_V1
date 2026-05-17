#ifndef __RTDEF_H__
#define __RTDEF_H__


/*****************************************************************************
 头文件声明：
******************************************************************************/
#include "stc.h"

		
/*
 * @brief  系统bool类型定义
 */
#define RT_TRUE                         1               /**< boolean true  */
#define RT_FALSE                        0               /**< boolean fails */


/*
 * @brief  系统基本数据类型定义
 */
typedef int8_t                  rt_int8_t;      /**<  8bit integer type */
typedef int16_t                  rt_int16_t;     /**< 16bit integer type */
typedef int32_t                   rt_int32_t;     /**< 32bit integer type */
typedef uint8_t                   rt_uint8_t;     /**<  8bit unsigned integer type */
typedef uint16_t                  rt_uint16_t;    /**< 16bit unsigned integer type */
typedef uint32_t                   rt_uint32_t;    /**< 32bit unsigned integer type */
typedef int                             rt_bool_t;      /**< boolean type */
typedef signed long                     rt_err_t;       /**< Type for error number */
typedef rt_uint32_t                     rt_tick_t;      /**< Type for tick count */



/*
 * @brief  系统双向循环链表类型定义
 */
struct rt_list_node
{
    struct rt_list_node* next;
    struct rt_list_node* prev;  
};
typedef struct rt_list_node     rt_list_t;



#endif /* __RTDEF_H__ */


