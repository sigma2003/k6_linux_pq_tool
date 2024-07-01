#ifndef __ISP_TYPES_H__
#define __ISP_TYPES_H__

/**---------------------------------------------------------------------------*
 **                         Compiler Flag                                     *
 **---------------------------------------------------------------------------*/
#ifdef __cplusplus
    extern   "C"
    {
#endif

/* ------------------------------------------------------------------------
** Constants
** ------------------------------------------------------------------------ */

#ifdef TRUE
#undef TRUE
#endif

#ifdef FALSE
#undef FALSE
#endif

#define TRUE   1   /* Boolean true value. */
#define FALSE  0   /* Boolean false value. */

#ifndef NULL
 #define NULL	0
#endif

#ifndef PNULL
#define PNULL	0
#endif
/* -----------------------------------------------------------------------
** Standard Types
** ----------------------------------------------------------------------- */
typedef unsigned char		BOOLEAN;

typedef unsigned char		uint8;
typedef unsigned short		uint16;
typedef unsigned long int	uint32;
typedef unsigned long long int uint64;


typedef signed char			int8;
typedef signed short		int16;
typedef signed long int		int32;

typedef unsigned char		boolean;

typedef unsigned char		uint8_t;
typedef unsigned short		uint16_t;
typedef unsigned long int	uint32_t;

typedef signed char			int8_t;
typedef signed short		int16_t;
typedef signed long int		int32_t;
/**---------------------------------------------------------------------------*
 **                         Compiler Flag                                     *
 **---------------------------------------------------------------------------*/
#ifdef __cplusplus
    }
#endif

#endif 


