/*
 * SPDX-FileCopyrightText: 2023 Unisoc (Shanghai) Technologies Co., Ltd
 * SPDX-License-Identifier: LicenseRef-Unisoc-General-1.0
 *
 * Copyright 2023 Unisoc (Shanghai) Technologies Co., Ltd.
 * Licensed under the Unisoc General Software License, version 1.0 (the License);
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * https://www.unisoc.com/en_us/license/UNISOC_GENERAL_LICENSE_V1.0-EN_US
 * Software distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 * See the Unisoc General Software License, version 1.0 for more details.
 */
#if !defined(AFX_GLOBAL_ERR_H__DE321B2F_78A9_42A3_8420_A9680F528D01__INCLUDED_)
#define AFX_GLOBAL_ERR_H__DE321B2F_78A9_42A3_8420_A9680F528D01__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//
#include "global_def.h"


//
//  Error code definition
//
typedef uint32  SPRESULT;


//
//   1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0 9 8 7 6 5 4 3 2 1 0
//  +---------------+---------------+-------------------------------+
//  |       R       |       M       |                E              | 
//  +---------------+---------------+-------------------------------+
//
//  where
//
//
//      R - reserved 
//
//      M - Modules
//
//      E - Error codes.
//

//
// Success codes
//
#define SP_OK                       ((SPRESULT)0x00000000L)

/*
//
// Generic test for success on any status value (non-negative numbers indicate success).
//
#define SPSUCC(res)                 ((SPRESULT)(res) >= 0)

//
// and the inverse
//
#define SPFAIL(res)                 ((SPRESULT)(res) < 0 )
*/
//
// Return the code
//
#define getResultCode(res)          ((res) & 0xFFFF)

//
//  Return the module
//
#define getResultModule(res)        (((res) >> 16) & 0xFF)

//
//  Return the severity
//
#define getResultSeverity(res)      (((res) >> 30) & 0x3)

//
// Create an SPRESULT value from component pieces
//
#define makeResultCode(mod,code) \
        ((SPRESULT) ( ((uint32)(mod&0xFF) << 16) | ((uint32)(code&0xFFFF))) )



///$$$
typedef enum
{
    /* Description ENU: FAIL*/
    /* Description CHS: 错误*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_BASE       =      0x0000,

    /* Description ENU: FAIL*/
    /* Description CHS: 错误*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_FAIL,

	/* Description ENU: Exception happen*/
	/* Description CHS: 异常错误*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_SYSTEM_EXCEPTION,        

	/* Description ENU: Invalid parameters*/
	/* Description CHS: 无效的参数*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_INVALID_PARAMETER,        

	/* Description ENU: Buffer is too small*/
	/* Description CHS: 输入缓存不足*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_BUFFER_TOO_SMALL,         

	/* Description ENU: Invalid pointer*/
	/* Description CHS: 无效的指针*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_POINTER,                 

	/* Description ENU: Invalid handle*/
	/* Description CHS: 无效的句柄*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_HANDLE,                  

	/* Description ENU: Allocate memory fail*/
	/* Description CHS: 内存分配错误*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_ALLOC_MEMORY,                                

	/* Description ENU: Not supported*/
	/* Description CHS: 功能尚未支持*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_NOT_SUPPORTED,                            

	/* Description ENU: User abort*/
	/* Description CHS: 用户停止*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_USER_ABORT,      

	/* Description ENU: TimeOut*/
	/* Description CHS: 测试超时*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_TIMEOUT,
        
	/* Description ENU: Create object fail*/
	/* Description CHS: 创建对象失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_CREATE_OBJECT,

	/* Description ENU: DUT is asserted*/
	/* Description CHS: 手机软件崩溃*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_DUT_ASSERT,

	/* Description ENU: File not exist*/
	/* Description CHS: 文件不存在*/
	/* Solution ENU: */
	/* Solution CHS: */
	SP_E_FILE_NOT_EXIST,  

    /* Description ENU: Open file fail*/
    /* Description CHS: 打开文件失败*/
    /* Solution ENU: Please confirm: 1. Whether file exists or not? 2. If file has been opened by another program like EXCEL, please close it at first！*/
    /* Solution CHS: 请检查文件是否存在？ 如果文件被其他程序已打开，比如EXCEL，请先关闭*/
    SP_E_OPEN_FILE,

    /* Description ENU: Read/Write file fail*/
    /* Description CHS: 读或写文件失败*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_FILE_IO,

    /* Description ENU: Empty file*/
    /* Description CHS: 空文件*/
    /* Solution ENU: Please check the file */
    /* Solution CHS: */
    SP_E_EMPTY_FAIL,

    /* Description ENU: LoadLibrary fail*/
    /* Description CHS: 加载动态库失败*/
    /* Solution ENU: Make sure the library(.dll) exists. */
    /* Solution CHS: 检查需要加载的动态库是否存在*/
    SP_E_LOAD_LIBRARY,

    /* Description ENU: Verify license certificate fail*/
    /* Description CHS: 许可文件验证失败*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_VERIFY_LICENSE,

    /* Description ENU: FAIL*/
    /* Description CHS: 错误*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_MAX_BASE_CODE = 0x100

} E_Common_E;
///&&&


//
// Module based error
// Example: 
// GPIB module error code definition
// typedef enum
// {
//      E_GPIB_BASE_ERROR = MODULE_BASE_ERROR(MODULE_GPIB),
//
//      E_GPIB_OPEN_FAIL,
//      E_GPIB_SEND_FAIL,
//      E_GPIB_MAX_ERROR
//
//  } E_GPIB_ERROR_CODE;

//

#define MODULE_BASE_ERROR(mod)          (makeResultCode((mod), SP_E_MAX_BASE_CODE))




/// Check the error code, if failure happen, return the error directly
/// Example:
///     CHKRESULT(SendCmd("*RST"));

#define CHKRESULT(statement)    {										\
									SPRESULT __sprslt = (statement);    \
									if (SP_OK != __sprslt)              \
									{                                   \
										return __sprslt;                \
									}                                   \
								}										\

#define CHKBOOL(statement)     {										\
                                    BOOL __sprslt = (statement);        \
                                    if (!__sprslt)                      \
                                    {                                   \
                                        return __sprslt;                \
                                    }                                   \
                               }

/// SeqParse
///$$$
typedef enum
{
    SP_E_SEQPARSE_INVALID_PARAMETER = makeResultCode(MODULE_SEQPARSE, SP_E_INVALID_PARAMETER),
	SP_E_SEQPARSE_FILE_NOT_EXIST    = makeResultCode(MODULE_SEQPARSE, SP_E_FILE_NOT_EXIST),

    SP_E_SEQPARSE_BASE_ERROR = MODULE_BASE_ERROR(MODULE_SEQPARSE),

	/* Description ENU: Load *.seq file fail*/
	/* Description CHS: 加载SEQ文件失败*/
	/* Solution ENU: Please confirm seq file exist*/
	/* Solution CHS: 请确认SEQ文件是否存在？*/
    SP_E_SEQPARSE_LOAD_FILE, 

	/* Description ENU: SEQ file has no <Header> tag*/
	/* Description CHS: SEQ文件内容格式不合法 - 找不到<Header>节点*/
	/* Solution ENU: */
	/* Solution CHS: */
	SP_E_SEQPARSE_NO_HEADER_NODE,

	/* Description ENU: SEQ file has no <Sequence> tag*/
	/* Description CHS: SEQ文件内容格式不合法 - 找不到<Sequence>节点*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_SEQPARSE_NO_SEQUENCE_NODE,

	/* Description ENU: Duplicated node <Node Name="xxx">*/
	/* Description CHS: SEQ文件内有重复节点<Node Name="xxx">*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_SEQPARSE_DUPLICATE_NODE,

} E_SEQPARSE_E;
///&&&
#if _MSC_VER > 1000
#pragma region LTE
#endif
///$$$
typedef enum
{
    SP_E_LTE_CALI_BASE = MODULE_BASE_ERROR(MODULE_LTE_CALI),
    //common
	/* Description ENU: Invalid Band*/
	/* Description CHS: 无效的band*/
	/* Solution ENU: Please confirm the input band is valid*/
	/* Solution CHS: 请检查band是否有效*/
    SP_E_LTE_CALI_INVALID_BAND,
	/* Description ENU: An exception error occurs during LTE RF calibration*/
	/* Description CHS: LTE RF校准过程中发生异常*/
	/* Solution ENU: Please check the log file for detailed information*/
	/* Solution CHS:请检查log文件获取更加详细的信息*/
    SP_E_LTE_CALI_RF_EXCEPTION,
	/* Description ENU: The XML configuration file is unformulated, please check the XML file*/
	/* Description CHS: XML配置文件不符合规范，请检查XML配置文件。*/
	/* Solution ENU: Modify the XML file in formula*/
	/* Solution CHS:按照规范修改XML文件*/
    SP_E_LTE_CALI_INVALID_XML_CONFIG,
	/* Description ENU: The scan result for AGC or APC is invalid.*/
	/* Description CHS: 无效的扫描结果*/
	/* Solution ENU: Rescan or check the log for detailed information to identify the root cause. The following case can result in the failure:
				AGC scan:
				1. The cell power count of sweeping result doesn't match the count of NV config file option.
				2. The required gain ranges couldn't be covered, maybe the minimum cell power optioned in XML file isn't correct or bad rx performance.
				APC scan:
				APT count of NV file option doesn't match the scan power control count.*/
	/* Solution CHS:重新扫描或者查看log文件确认根本原因. 下列原因会导致这个错误发生：
				AGC扫描：
				1. 扫描的信号点数量和NV文件中配置的数量不匹配。
				2. 要求的RX范围不能被覆盖，或许是因为XML文件中最小信号强度配置不正确或者RX性能不好。
				APC 扫描：
				NV文件中配置的APT数量和扫描的功率点的数量不匹配*/
    SP_E_LTE_CALI_INVALID_SCAN_DATA,
	/* Description ENU: The selected band to do calibration  is not supported.*/
	/* Description CHS: 需要校准的band不支持*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
    SP_E_LTE_CALI_NOT_SUPPORT_BAND,
	/* Description ENU: No band is selected for LTE calibration*/
	/* Description CHS: 没有选择band进行校准*/
	/* Solution ENU: Select the expected band to do calibration*/
	/* Solution CHS:选择需要校准的band进行校准*/
    SP_E_LTE_CALI_NO_BAND_SELECTED,
    /* Description ENU: The gain index value for AGC calibration is invalid*/
	/* Description CHS: 用于AGC校准的控制字不正确*/
	/* Solution ENU: Please check NV file and confirm the parameters for AGC calibration are correct.*/
	/* Solution CHS: 请检查NV文件并确认AGC校准的参数正确。*/
    SP_E_LTE_CALI_UNEXPECTED,
	/* Description ENU: The download checksum value read from NV is invalid*/
	/* Description CHS: NV download checksum 值无效*/
	/* Solution ENU: Please check the nv file*/
	/* Solution CHS: 检查NV文件*/
    SP_E_LTE_CALI_INVALID_CHECKSUM,

    /* Description ENU: LTE NV version is not supported*/
    /* Description CHS: LTE NV的版本号不被支持*/
    /* Solution ENU: Please confirm the SEQ file is correct.*/
    /* Solution CHS: 请确认项目选择是否正确.*/
    SP_E_LTE_CALI_INVALID_CALI_VERSION,

    //Apc
	/* Description ENU: APC calibration initial operation failed*/
	/* Description CHS: APC校准初始化操作失败*/
	/* Solution ENU: Restart APC calibration or check the log file for detailed information*/
	/* Solution CHS: 重新APC校准或者查看LOG文件查找更加详细的信息*/
    SP_E_LTE_CALI_APC_INIT_FAIL,
	/* Description ENU: Calculate the slope for APC calibration result failed*/
	/* Description CHS: APC校准结果计算斜率失败*/
	/* Solution ENU: Maybe the transmit character is nonlinearity or check the RF path connection.*/
	/* Solution CHS: 发射是非线性的或者RF通路连接有问题*/
    SP_E_LTE_CALI_APC_SLOPE_CALC_FAIL,
	/* Description ENU: Distance between measured power and the expected power is large*/
	/* Description CHS: 测量不到期望的功率值*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
    SP_E_LTE_CALI_APC_GET_TARGET_FAIL,
	/* Description ENU: APC control word of scan operation is invalid*/
	/* Description CHS: apc扫描到的功率控制字是无效的*/
	/* Solution ENU: Please rescan, if any issue please check the log file and consult the RF engineer*/
	/* Solution CHS: 重新扫描，如果还有问题，请查看log文件并咨询RF工程师*/
    SP_E_LTE_CALI_APC_SCAN_INVALID_RESULT,
	/* Description ENU: The measured power for APC scan is invalid*/
	/* Description CHS: apc扫描到的功率是无效值*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
    SP_E_LTE_CALI_APC_SCAN_INVALID_DATA,
	/* Description ENU: Distance between measured power and the expected power is over the tolerance*/
	/* Description CHS: 测量不到期望的功率值*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
    SP_E_LTE_CALI_APC_SCAN_NO_TARGET_POWER,
	/* Description ENU: The APT config is invalid*/
	/* Description CHS: apt 配置信息错误*/
	/* Solution ENU: Please check apt config information in nv file*/
	/* Solution CHS: 请检查NV文件中APT配置信息是否正确*/
    SP_E_LTE_CALI_APC_INVALID_NV_APT_CONFIG,
	/* Description ENU: The APC measurement of compensation channels failed*/
	/* Description CHS: apc 校准补偿信道失败*/
	/* Solution ENU: Please check the log file, maybe the root cause is the frequency flatness*/
	/* Solution CHS: 检查log文件，或许是信道平坦度太差引起的，也可能是其它原因*/
    SP_E_LTE_CALI_APC_SEARCH_COMP_FAIL,
	/* Description ENU: The measured APC power is invalid*/
	/* Description CHS: apc 校准测量到的功率无效*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
    SP_E_LTE_CALI_APC_INVALID_POWER,

    //Tx Dc
	/* Description ENU: Can't find the expected power in APT config*/
	/* Description CHS: 在APT配置中没有dc校准期望的功率点*/
	/* Solution ENU: Please check the APT config information*/
	/* Solution CHS: 检查NV apt配置信息*/
    SP_E_LTE_CALI_TX_DC_INIT_SEARCH_POWER_FAIL,


    //Agc
	/* Description ENU: The option channel count is different between required and response for agc API function*/
	/* Description CHS: AGC函数发送和接收到的信道数量不一致*/
	/* Solution ENU: It is caused by SW, maybe the SW version is not correct. Anyway please contact SW engineer and share the detailed log file.*/
	/* Solution CHS: 手机软件引起的，或许是软件版本不正确。请联系软件工程师，并提供详细的log文件*/
    SP_E_LTE_CALI_AGC_PHONE_API_INVALID_RET = SP_E_LTE_CALI_BASE + 0x50,
	/* Description ENU: The response RSSI value is out of range for AGC calibration*/
	/* Description CHS: AGC校准的RSSI返回值超出了范围*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_RSSI_OUT_OF_RANGE,
	/* Description ENU: The response gain value of reference frequency is out of range for AGC calibration*/
	/* Description CHS: 参考信道AGC校准的Gain返回值超出了范围*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_GAIN_OUT_OF_RANGE,
	/* Description ENU: The response gain value of compensation frequency is out of range for AGC calibration*/
	/* Description CHS: AGC校准的补偿信道Gain返回值超出了范围*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_COMP_GAIN_OUT_OF_RANGE,
	/* Description ENU: AGC scan operation failed*/
	/* Description CHS: AGC校准扫描失败*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_SCAN_FAIL,
	/* Description ENU: There is no agc specification in NV file*/
	/* Description CHS: NV文件中无agc spec*/
	/* Solution ENU: Please check the NV file*/
	/* Solution CHS: 情检查NV文件*/
    SP_E_LTE_CALI_AGC_NO_NV_SPEC,

    //Irr
	/* Description ENU: IRR Calibration failed at Amplitude*/
	/* Description CHS: IRR校准幅度失败*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_IRR_AMP_FAIL,
	/* Description ENU: IRR Calibration failed at phase*/
	/* Description CHS: IRR校准相位失败*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
    SP_E_LTE_CALI_AGC_IRR_PHASE_FAIL,


    //Power detect
	/* Description ENU: Option for power detect measure is invalid*/
	/* Description CHS: Power detect 校准的配置无效*/
	/* Solution ENU: The option measurement count for power detect is fixed in code, please contact RD engineer and share the detailed info*/
	/* Solution CHS: Power detect 校准点数在代码里面是定值，请联系研发人员并提供详细的信息*/
    SP_E_LTE_CALI_PDT_INVALID_ALGO_DATA = SP_E_LTE_CALI_BASE + 0x100,
	/* Description ENU: The RF transmit has reached saturated status during Power detect calibration*/
	/* Description CHS: Power detect校准时发射达到饱和状态*/
	/* Solution ENU: Please check the log file for detailed information, any question please contact RF engineer*/
	/* Solution CHS: 检查log文件获取详细信息，任何问题请联系RF工程师*/
	SP_E_LTE_CALI_PDT_SATURATION,
	/* Description ENU: The measured power is invalid for power detect calibration*/
	/* Description CHS: Power detect校准测量到的功率无效*/
	/* Solution ENU: The distance between measured power and expected power is over limit, please check the RF path*/
	/* Solution CHS: 测量功率和期望功率的差距过大，请检查RF通路*/
    SP_E_LTE_CALI_PDT_INVALID_POWER,
	/* Description ENU: No linearity range is found during power detect calibration*/
	/* Description CHS: Power detect校准时未找到线性区间*/
	/* Solution ENU: Maybe the RF path has some issues, you can check the log file for detailed information.*/
	/* Solution CHS: 可能射频通路有问题，请查看log文件获取详细信息*/
    SP_E_LTE_CALI_PDT_NO_LINEARITY_RANGE,
	/* Description ENU: 3 ranges is nonlinearity for power detect calibration*/
	/* Description CHS: Power detect校准, 3段都是非线性的*/
	/* Solution ENU: Maybe the RF path has some issues, you can check the log file for detailed information.*/
	/* Solution CHS: 可能射频通路有问题，请查看log文件获取详细信息*/
    SP_E_LTE_CALI_PDT_3_VALID_RANGE,
	/* Description ENU: No range is linearity for power detect calibration*/
	/* Description CHS: Power detect校准, 未发现线性区间*/
	/* Solution ENU: Bad RF measurement path or RF performance can cause the issue, you can check the log file for detailed information.*/
	/* Solution CHS: 可能射频通路有问题，请查看log文件获取详细信息*/
    SP_E_LTE_CALI_PDT_0_VALID_RANGE,
    /* Description ENU: Rssi Out of Spec*/
    /* Description CHS: Lte AFC RSSI 超出范围*/
    /* Solution ENU: Make sure the cable is correctly connected*/
    /* Solution CHS: 请检测射频线是否连接正确。同时手机RX接收性能无问题*/
    SP_E_LTE_CALI_AFC_RSSI_OUT_OF_RANGE,
    /* Description ENU: Lte DL afc Cali Fail*/
    /* Description CHS: Lte AFC 校准失败*/
    /* Solution ENU: Make sure the cable is correctly connected*/
    /* Solution CHS: 请检测射频线是否连接正确。同时手机RX接收性能无问题*/
    SP_E_LTE_CALI_DL_AFC,

	//Agc Add
	/* Description ENU: Num of RxConfig arrWord is invalid;*/
	/* Description CHS: Rx控制字个数不正确*/
	/* Solution ENU: It is caused by NV, maybe the NV config is not correct. Anyway please contact RF engineer and share the detailed log file.*/
	/* Solution CHS: 手机NV引起的，或许是NV配置不正确。请联系射频工程师，并提供详细的log文件*/
	SP_E_LTE_CALI_INVALID_AGC_Word_Count,
} ERROR_CODE_LTE_CALI_E;
///&&&

///$$$
typedef enum
{
    SP_E_LTE_FT_BASE = MODULE_BASE_ERROR(MODULE_LTE_FT),
    // Common
    /* Description ENU: Test result out of spec */
    /* Description CHS: 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_LMT_TEST_RESULT_FAIL,
    /* Description ENU:  LTE LMT sync fail*/
    /* Description CHS:  LTE 非信令测试同步失败*/
    /* Solution ENU:  1 Check the instrument license.   
                      2 Make sure the cable is correctly connected. 
                      3 Whether the DUT supports the Selected Test Bands*/
    /* Solution CHS:  1 检测仪表的license是否过期。  
                      2 确认射频线连接正确  
                      3 确认手机是否支持这个Band*/
    SP_E_LTE_LMT_SYNC,
    /* Description ENU: Get LTE LMT config from XML fail */
    /* Description CHS: 从XML读取参数失败。 */
    /* Solution ENU:  Make sure the Params in the XML File is OK. */
    /* Solution CHS:  确认XML文件中配置的参数是否正常*/
    SP_E_LTE_GETFILECONFIG,
    /* Description ENU: Max Power Test result out of spec */
    /* Description CHS: Max Power 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_MAX_POWER,
    /* Description ENU: Min Power Test result out of spec */
    /* Description CHS: Min Power 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_MIN_POWER,
    /* Description ENU: Freq Error Test result out of spec */
    /* Description CHS: Freq Error 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_FREQ_ERROR,
    /* Description ENU: ACLR Test result out of spec */
    /* Description CHS: ACLR 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_ACLR,
    /* Description ENU: OBW Test result out of spec */
    /* Description CHS: OBW 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_OBW,
    /* Description ENU: SEM Test result out of spec */
    /* Description CHS: SEM 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_SEM,
    /* Description ENU: EVM Test result out of spec */
    /* Description CHS: EVM 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_EVM,
    /* Description ENU: BLER Test result out of spec */
    /* Description CHS: BLER 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_BLER,
    /* Description ENU: Carrier Leakage Test result out of spec */
    /* Description CHS: Carrier Leakage 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_CL,
    /* Description ENU: IBE(inband emission) Test result out of spec */
    /* Description CHS: IBE(inband emission)测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_IBE,
    /* Description ENU: EESF Test result out of spec */
    /* Description CHS: EESF 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_EESF,
    /* Description ENU: Max Power Reduce Test result out of spec */
    /* Description CHS: Max Power Reduce测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_MPR,
    /* Description ENU: RSRP Test result out of spec */
    /* Description CHS: RSRP 测试值超出门限*/
    /* Solution ENU:  1 Make sure the DUT has been correctly calibrated.  
                      2 Ask RF Engineer to make sure whether the DUT is OK. 
                      3 If the fail item is BLER, make sure whether the environment is OK*/
    /* Solution CHS:  1 确认手机已经完成校准。 
                      2 和RF工程师确认手机功能是否OK 
                      3 如果是BLER的问题，那么确认是否是环境干扰。*/
    SP_E_LTE_TESTITEM_RSRP,
} ERROR_CODE_LTE_FT_E;
///&&&

#if _MSC_VER > 1000
#pragma endregion
#endif

///$$$
typedef enum
{
    // Instrument error.

    SP_E_RF_INVALID_PARAMETER   = makeResultCode(MODULE_RFTESTER, SP_E_INVALID_PARAMETER),
    SP_E_RF_NOT_SUPPORTED       = makeResultCode(MODULE_RFTESTER, SP_E_NOT_SUPPORTED),
    SP_E_RF_POINTER             = makeResultCode(MODULE_RFTESTER, SP_E_POINTER),
    SP_E_RF_TIME_OUT            = makeResultCode(MODULE_RFTESTER, SP_E_TIMEOUT),
    SP_E_RF_ALLOC_MEMORY        = makeResultCode(MODULE_RFTESTER, SP_E_ALLOC_MEMORY),
    SP_E_RF_BUFFER_TOO_SMALL    = makeResultCode(MODULE_RFTESTER, SP_E_BUFFER_TOO_SMALL),

    SP_E_RF_BASE_ERROR          = MODULE_BASE_ERROR(MODULE_RFTESTER),
    /* Description ENU: The instrument failed to open.*/
    /* Description CHS: 仪器打开失败。*/
    /* Solution ENU:  Verify that the instrument address is configured correctly and that the GPIB connection is correct.*/
    /* Solution CHS:  确认仪器地址配置是否正确，GPIB连接是否有问题。*/
    SP_E_RF_DEVICE_NOT_OPEN,            // Device is not opened
    /* Description ENU: Failed to create instrument resource handle.*/
    /* Description CHS: 创建仪器资源句柄失败。*/
    /* Solution ENU:  Check the enviornment, possible GPIB open failed.*/
    /* Solution CHS:  检查环境配置，可能GPIB打开失败。*/
    SP_E_RF_CREATE_RESOURCE,            // Create device resource failed
    /* Description ENU: Failed to fetch instrument resource handle.*/
    /* Description CHS: 获取仪器资源句柄失败。*/
    /* Solution ENU:  More than one case will appear such a mistake, access to resources overtime, there may be a deadlock.*/
    /* Solution CHS:  一拖多的情况下会出现这种错误，获取资源超时，可能出现了死锁。*/
    SP_E_RF_GET_RESOURCE,	            // Get device resource.
    /* Description ENU: Failed to release instrument resource handle.*/
    /* Description CHS: 释放仪器资源句柄失败。*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_RF_RELEASE_RESOURCE,		    // Release device resource.
    /* Description ENU: Failed to release instrument resource handle.*/
    /* Description CHS: 释放仪器资源句柄失败。*/
    /* Solution ENU: */
    /* Solution CHS:  */
    SP_E_RF_INVALID_RESOURCE,           // Invalid resource
    /* Description ENU: The accuracy of measurement results may be impaired because the input signal level was too high.*/
    /* Description CHS: 由于输入信号电平过高，测量结果的精度可能不准确。*/
    /* Solution ENU:  The power of the handset is burnt or the desired power setting in the instrument does not take effect.*/
    /* Solution CHS:  手机发射的功率有毛刺或者仪器中的期望功率设置不生效。*/
    SP_E_RF_OVER_RANGE,					// Input signal is over range.
    /* Description ENU: The accuracy of measurement results may be impaired because the input signal level was too low.*/
    /* Description CHS: 由于输入信号电平过低，测量结果的精度可能不准确。*/
    /* Solution ENU:  The power of the handset is exception or the desired power setting in the instrument does not take effect.*/
    /* Solution CHS:  手机发射的功率有异常或者仪器中的期望功率设置不生效。*/
    SP_E_RF_UNDER_RANGE,				// Input signal is under range.
    /* Description ENU: The number of test results obtained from the instrument is incorrect.*/
    /* Description CHS: 从仪器获取的测试结果的个数有误。*/
    /* Solution ENU:  Possible version of the instrument.*/
    /* Solution CHS:  可能仪器版本的问题。*/
    SP_E_RF_INVALID_RESULT,		        // There is no measurement result and returns NAN or invalid result
    /* Description ENU: The handset establishes a call failure with the instrument in signaling mode.*/
    /* Description CHS: 手机跟仪器在信令模式下建立呼叫失败。*/
    /* Solution ENU:  There may be problems with the mobile communication module, need to find DSP confirmation.*/
    /* Solution CHS:  可能手机通信模块有问题，需要找DSP确认。*/
    SP_E_RF_MAKE_CALL,					// Make call failed.
    /* Description ENU: The measurement is not over and the test results are not available.*/
    /* Description CHS: 测量还未结束，无法获取测试结果。*/
    /* Solution ENU:  There is a problem with the phone side emission or the instrument measurement function is abnormal.*/
    /* Solution CHS:  手机侧发射有问题或者仪器测量功能异常。*/
    SP_E_RF_RESULT_NOT_READY,			// Measurement is not ready.
    /* Description ENU: Initialization of FDT mode failed.*/
    /* Description CHS: 初始化FDT模式失败。*/
    /* Solution ENU:  There may be a problem with the instrument software or hardware.*/
    /* Solution CHS:  可能仪器软件或者硬件有问题。*/
    SP_E_RF_INIT_FDT,					// Initiate FDT failed.
    /* Description ENU: The phone can not register to the network in signaling mode.*/
    /* Description CHS: 信令模式下手机无法注册到网络。*/
    /* Solution ENU:  There may be problems with the mobile communication module, need to find DSP confirmation.*/
    /* Solution CHS:  可能手机通信模块有问题，需要找DSP确认。*/
    SP_E_RF_REGISTERED,					// Register to instrument failed.
    /* Description ENU: The required waveform file does not exist.*/
    /* Description CHS: 需要的波形文件不存在。*/
    /* Solution ENU:  Contact the correspondent interface to obtain the required waveform file.*/
    /* Solution CHS:  跟展讯对应接口人联系获取需要的波形文件。*/
    SP_E_RF_WAVEFORM_FILE_NOT_EXIST,	// Waveform file is not exist.
    /* Description ENU: Measurement error.*/
    /* Description CHS: 测量错误。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_MEASURE_ERROR,              // Error happen while measuring
    /* Description ENU: In the signaling test mode, the handset is disconnected from the instrument.*/
    /* Description CHS: 信令测试模式下掉话。*/
    /* Solution ENU:  There may be problems with the mobile communication module, need to find DSP confirmation.*/
    /* Solution CHS:  可能手机通信模块有问题，需要找DSP确认。*/
    SP_E_RF_CALL_DROPPED,               // Call is dropped.
    /* Description ENU: Reset the instrument failed.*/
    /* Description CHS: 复位仪器失败。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_RESET,                      // Reset instrument failed.
    /* Description ENU: ILPC test results exceeded.*/
    /* Description CHS: ILPC测试结果超标。*/
    /* Solution ENU:  May be a hardware problem, need to find RF confirmation.*/
    /* Solution CHS:  可能硬件问题，需要找RF确认。*/
    SP_E_RF_ILPC,                       // ILPC test failed.
    /* Description ENU: There is a problem with the number of RF Port returns.*/
    /* Description CHS: 仪器查询RF Port返回的数目有问题。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_PORT_NUMBER,                // Query port 
    /* Description ENU: The instrument could not synchronize to the RF input signal.*/
    /* Description CHS: 仪器无法识别手机信号。*/
    /* Solution ENU:  There may be problems with the mobile communication module, need to find DSP confirmation.*/
    /* Solution CHS:  可能手机通信模块有问题，需要找DSP确认。*/
    SP_E_RF_SYNC_ERROR,                 // Synchronization error
    /* Description ENU: The switching mode fails in signaling mode.*/
    /* Description CHS: 信令模式下切换制式失败。*/
    /* Solution ENU:  There may be problems with the mobile communication module, need to find DSP confirmation.Possible instrument problems.*/
    /* Solution CHS:  可能手机通信模块有问题，需要找DSP确认；也有可能是仪器问题。需要逐个确认。*/
    SP_E_RF_HAND_OVER_MODE,             // Hand over mode.
    /* Description ENU: Set mode failed.*/
    /* Description CHS: 设置制式失败。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_SET_OPERATION_MODE,         // Set operation mode failed.
    /* Description ENU: Set PCL failed.*/
    /* Description CHS: PCL设置失败。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_SET_PCL,                    // Set pcl failed.
    /* Description ENU: Initialize test item failed.*/
    /* Description CHS: 初始化测试失败。*/
    /* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
    SP_E_RF_SET_ITEM_MASK,              // Set ItemMask failed.
    /* Description ENU: Set RF port failed.*/
    /* Description CHS: 设置仪器RF Port失败。*/
    /* Solution ENU:  Instrument RF Port input and output of two functions, the port may not be set to support the input function.*/
    /* Solution CHS:  仪器的RF Port分输入输出两种功能，可能设置中的portmapping配置的port并不支持相应的功能。*/
    SP_E_RF_SET_RF_PORT,                // Set rf port failed.
	/* Description ENU: Instrument state error.*/
	/* Description CHS: 仪表出现状态错误。*/
	/* Solution ENU:  Possible instrument problems, need to contact the instrument FAE solution.*/
    /* Solution CHS:  可能仪器问题，需要联系仪器FAE解决。*/
	SP_E_RF_STATE_ERROR,                // Instrument state error
    /* Description ENU: Undefined.*/
    /* Description CHS: 未定义。*/
    /* Solution ENU:  Undefined.*/
    /* Solution CHS:  未定义。*/
    SP_E_RF_UNDEFINED				
} E_RFTESTER_ERROR_CODE;
///&&&

///$$$
typedef enum
{
    SP_E_DC_INVALID_PARAMETER   = makeResultCode(MODULE_DCSOURCE, SP_E_INVALID_PARAMETER),
    SP_E_DC_NOT_SUPPORTED       = makeResultCode(MODULE_DCSOURCE, SP_E_NOT_SUPPORTED),
    SP_E_DC_POINTER             = makeResultCode(MODULE_DCSOURCE, SP_E_POINTER),
    SP_E_DC_TIME_OUT            = makeResultCode(MODULE_DCSOURCE, SP_E_TIMEOUT),
    SP_E_DC_CREATE_OBJECT       = makeResultCode(MODULE_DCSOURCE, SP_E_CREATE_OBJECT),
    SP_E_DC_ALLOC_MEMORY        = makeResultCode(MODULE_DCSOURCE, SP_E_ALLOC_MEMORY),

    SP_E_DC_BASE_ERROR          = MODULE_BASE_ERROR(MODULE_DCSOURCE),
    /* Description ENU: Source code issue. DC source is not opened.*/
    /* Description CHS: 代码问题。电源没有被打开。*/
    /* Solution ENU:  Please send and receive command when you have confirmed that the DC source had already opened.*/
    /* Solution CHS:  请确保电源已经被打开后，再进行收发指令。*/
    SP_E_DC_DEVICE_ISNOT_OPEN,
    /* Description ENU: Voltage or Current is not in the valid range.*/
    /* Description CHS: 电压或者电流不在有效范围内*/
    /* Solution ENU:  Please check voltage setting, and check the HW & Test environment*/
    /* Solution CHS:  请检查电压设置，并检查硬件和测试环境。*/
    SP_E_DC_OVERFLOW,
    /* Description ENU: Initialize PowerSupply fail.*/
    /* Description CHS: 初始化程控电源失败*/
    /* Solution ENU: Please confirm the GPIB setting and connection between PC and PowerSupply.*/
    /* Solution CHS: 确认仪器地址配置是否正确，GPIB连接是否有问题。*/
    SP_E_DC_INITIALIZE_FAIL,
	
	/* Description ENU: Invalid channel number.*/
    /* Description CHS: 无效的电源通路输入参数*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_DC_INVALID_CHANNEL


} E_DCS_ERROR_CODE;
///&&&

/// Container
///$$$
typedef enum
{
    SP_E_CONTAINER_INVALID_PARAMETER    = makeResultCode(MODULE_CONTAINER, SP_E_INVALID_PARAMETER),
    SP_E_CONTAINER_INVALID_POINTER      = makeResultCode(MODULE_CONTAINER, SP_E_POINTER),
    SP_E_CONTAINER_MEMORY_ALLOC         = makeResultCode(MODULE_CONTAINER, SP_E_ALLOC_MEMORY),

    SP_E_CONTAINER_BASE_ERROR           = MODULE_BASE_ERROR(MODULE_CONTAINER),

	/* Description ENU: Specified named share memory not exist*/
	/* Description CHS: 指定共享内存不存在*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_CONTAINER_MEMORY_NOT_EXIST,

	/* Description ENU: Specified named share memory is too small*/
	/* Description CHS: 存储共享内存空间小于读取长度*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_CONTAINER_MEMROY_TOO_SMALL,

	/* Description ENU: Specified named share memory is read-only*/
	/* Description CHS: 指定共享内存属性是只读*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_CONTAINER_MEMORY_IS_READONLY
} SP_CONTAINER_ERROR;
///&&&

///$$$
typedef enum
{
    SP_E_PHASECHECK_BASE = MODULE_BASE_ERROR(MODULE_PHASECHECK),
    
	/* Description ENU: Invalid PhaseCheck magic number*/
	/* Description CHS: 无效的PhaseCheck数据 - Magic Number*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_PHASECHECK_INVALID_MAGIC_NUMBER,

	/* Description ENU: Specified station not exist*/
	/* Description CHS: 测试站位不存在*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_PHASECHECK_STATION_NOT_EXIST,

	/* Description ENU: The test result of specified station is failure*/
	/* Description CHS: 指定测试站位测试结果未通过*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_PHASECHECK_STATION_TEST_FAIL,

	/* Description ENU: The station has not been tested yet*/
	/* Description CHS: 指定测试站位未经过测试*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_PHASECHECK_STATION_NOT_TESTED,

	/* Description ENU: Update station result failed*/
	/* Description CHS: 更新站位测试结果失败*/
	/* Solution ENU:  */
	/* Solution CHS:  */
    SP_E_PHASECHECK_STATION_UPDATE_FAIL,

    /* Description ENU: Load PhaseCheck fail*/
    /* Description CHS: 读取站位信息失败*/
    /* Solution ENU:  Check whether PhaseCheck has been initialized or not*/
    /* Solution CHS:  请检查站位信息是否初始化*/
    SP_E_PHASECHECK_LOAD_FAIL,

    /* Description ENU: Invalid PhaseCheck.ini file*/
    /* Description CHS: PhaseCheck.ini文件内容不正确*/
    /* Solution ENU:  Please check the content of PhaseCheck.ini file*/
    /* Solution CHS:  请检查PhaseCheck.ini文件内容是否正确*/
    SP_E_PHASECHECK_INVALID_CONFIGURATION_FILE,
    
} ERROR_CODE_PHASE_CHECK_E;
///&&&

///$$$
typedef enum
{
    SP_E_SPAT_INVALID_PARAMETER = makeResultCode(MODULE_SPATLIB, SP_E_INVALID_PARAMETER),
    SP_E_SPAT_NOT_SUPPORT       = makeResultCode(MODULE_SPATLIB, SP_E_NOT_SUPPORTED),
    SP_E_SPAT_INVALID_HANDLE    = makeResultCode(MODULE_SPATLIB, SP_E_HANDLE),
    SP_E_SPAT_CREATE_OBJECT     = makeResultCode(MODULE_SPATLIB, SP_E_CREATE_OBJECT),
    SP_E_SPAT_TIMEOUT           = makeResultCode(MODULE_SPATLIB, SP_E_TIMEOUT),
    SP_E_SPAT_INVALID_POINTER   = makeResultCode(MODULE_SPATLIB, SP_E_POINTER),
    SP_E_SPAT_ALLOC_MEMORY      = makeResultCode(MODULE_SPATLIB, SP_E_ALLOC_MEMORY),
    SP_E_SPAT_SYSTEM_EXCEPTION  = makeResultCode(MODULE_SPATLIB, SP_E_SYSTEM_EXCEPTION),

    SP_E_SPAT_BASE_ERROR        = MODULE_BASE_ERROR(MODULE_SPATLIB),

	/* Description ENU: Starting GPS function fails.*/
	/* Description CHS: 启动GPS功能失败。*/
	/* Solution ENU:  Please check GPS function.*/
	/* Solution CHS:  请检查GPS功能*/
	SP_E_SPAT_START_GPS,

	/* Description ENU: Getting temperature from sensor for TSX calibration fails .*/
	/* Description CHS: 获取TSX校准传感器温度失败。*/
	/* Solution ENU:  */
	/* Solution CHS:  */
	SP_E_SPAT_GET_TEMPERATURE,

	/* Description ENU: Getting network information fails.*/
	/* Description CHS: 获取手机网络信息失败。*/
	/* Solution ENU:  */
	/* Solution CHS:  */
	SP_E_SPAT_NETWORK_INFO,

	/* Description ENU: Tool code occured exception.*/
	/* Description CHS: 工具代码发生异常。*/
	/* Solution ENU:  Please contact tool development.*/
	/* Solution CHS:  请联系工具开发*/
    SP_E_SPAT_USER_EXCEPTION,
	/* Description ENU: Spatlib startup fail.*/
	/* Description CHS: Spatlib 启动失败。*/
	/* Solution ENU:  Please contact tool development.*/
	/* Solution CHS:  请联系工具开发。*/
    SP_E_SPAT_STARTUP,
	/* Description ENU: Spatlib load *.seq fail.*/
	/* Description CHS: Spatlib 读取SEQ配置失败。*/
	/* Solution ENU:  Please check SEQ file.*/
	/* Solution CHS:  请检查SEQ文件是否正确。*/
    SP_E_SPAT_LOAD_XML,
	/* Description ENU: Load NV from DUT fail.*/
	/* Description CHS: 从DUT读取NV失败。*/
	/* Solution ENU:  Please check DUT SW version.*/
	/* Solution CHS:  请检测DUT的软件版本。*/
    SP_E_SPAT_LOAD_NV,
    /* Description ENU: Load NV of auto band from DUT fail.*/
    /* Description CHS: 从DUT读取auto band NV失败。*/
    /* Solution ENU:  Please check DUT SW version and nv setting.*/
    /* Solution CHS:  请检测DUT的软件版本以及NV设置。*/
    SP_E_SPAT_LOAD_AUTO_BAND_NV,
	/* Description ENU: Not found SEQ specified action in spatlib.*/
	/* Description CHS: Spatlib里找不到SEQ指定的action*/
	/* Solution ENU:  Please check SEQ file.*/
	/* Solution CHS:  请检查SEQ文件是否正确。*/
    SP_E_SPAT_ACTION_NOT_EXIST,
	/* Description ENU: Test value out of rang.*/
	/* Description CHS: 测试指标超出限值。*/
	/* Solution ENU:  Please contact the RF engineer or do recalibration.*/
	/* Solution CHS:  请联系RF工程师或者重新校准。*/
    SP_E_SPAT_OUT_OF_RANGE,
	/* Description ENU: Invalid test data.*/
	/* Description CHS: 无效的测试数据。*/
	/* Solution ENU:  Please check DUT SW version.*/
	/* Solution CHS:  请检测DUT的软件版本。*/
    SP_E_SPAT_INVALID_DATA,
	/* Description ENU: Invalid test response.*/
	/* Description CHS: 无效的回复数据。*/
	/* Solution ENU:  Please check DUT SW version.*/
	/* Solution CHS:  请检测DUT的软件版本。*/
    SP_E_SPAT_INVALID_RESPONSE,
	/* Description ENU: Test Fail.*/
	/* Description CHS: 测试失败。*/
	/* Solution ENU:  Please check test environment or DUT status.*/
	/* Solution CHS:  请检测测试环境或者DUT状态。*/
    SP_E_SPAT_TEST_FAIL,
	/* Description ENU: User not input specified barcode.*/
	/* Description CHS: 用户没有输入指定的串号。*/
	/* Solution ENU:  Please input valid barcode.*/
	/* Solution CHS:  请输入有效的串号。*/
    SP_E_SPAT_USER_NOT_INPUT,
	/* Description ENU: DUT can not register online.*/
	/* Description CHS: DUT不能注册网络。*/
	/* Solution ENU:  Please check instrument or DUT status.*/
	/* Solution CHS:  请检查手机或者仪表状态。*/
    SP_E_SPAT_NEWORK_REGISTER,
	/* Description ENU: DUT can not make call with instrument.*/
	/* Description CHS: DUT不能呼叫至仪表。*/
	/* Solution ENU:  Please check instrument or DUT status.*/
	/* Solution CHS:  请检查手机或者仪表状态。*/
    SP_E_SPAT_MAKE_CALL,
	/* Description ENU: DUT drops call.*/
	/* Description CHS: 手机掉话。*/
	/* Solution ENU:  Please check instrument or DUT status.*/
	/* Solution CHS:  请检查手机或者仪表状态。*/
	SP_E_SPAT_DROP_CALL,
	/* Description ENU: Tool can not load instrument setting.*/
	/* Description CHS: 工具不能读取仪表配置。*/
	/* Solution ENU:  Please contact tool development.*/
	/* Solution CHS:  请联系工具开发。*/
    SP_E_SPAT_LOAD_INS_SETTING,
	/* Description ENU: Test action need programmable power supply.*/
	/* Description CHS: 测试功能需求程控电源。*/
	/* Solution ENU:  Please provide programmable power supply.*/
	/* Solution CHS:  请配置程控电源*/
    SP_E_SPAT_NO_DCSOURCE,

	/* Description ENU: APC scan fail.*/
	/* Description CHS: APC扫描失败。*/
	/* Solution ENU:  Please contact the RF engineer or check test environment .*/
	/* Solution CHS:  请联系RF工程师或者检查测试环境。*/
    SP_E_SPAT_APC_SCAN,
	/* Description ENU: APC calculate nv fail.*/
	/* Description CHS: APC计算NV失败。*/
	/* Solution ENU:  Please contact the RF engineer or check test environment .*/
	/* Solution CHS:  请联系RF工程师或者检查测试环境。*/
    SP_E_SPAT_APC_CALCULATE,
	/* Description ENU: Load loss data from golden board fail.*/
	/* Description CHS: 从金板读取loss数据失败。*/
	/* Solution ENU:  Please check golden board status.*/
	/* Solution CHS:  请确认金板状态。*/
    SP_E_SPAT_LOSS_LOAD_FROM_PHONE,
	/* Description ENU: Save loss data to golden board fail.*/
	/* Description CHS: 向金板写入loss数据失败。*/
	/* Solution ENU:  Please check golden board status.*/
	/* Solution CHS:  请确认金板状态。*/
    SP_E_SPAT_LOSS_SAVE_TO_PHONE,
	/* Description ENU: Check loss data size fail.*/
	/* Description CHS: 检查loss数据大小失败。*/
	/* Solution ENU:  Please check golden board status.*/
	/* Solution CHS:  请确认金板状态。*/
    SP_E_SPAT_LOSS_SIZE_INVALID,
	/* Description ENU: Instrument can't measure the DUT power.*/
	/* Description CHS: 仪表不能测量DUT功率。*/
	/* Solution ENU:  Please check golden board RF status.*/
	/* Solution CHS:  请确认金板RF状态。*/
    SP_E_SPAT_LOSS_TUNE_PWR,
	/* Description ENU: There has no golden sample calibration data.*/
	/* Description CHS: 手机中没有金板校准数据。*/
	/* Solution ENU:  Please check golden board status.*/
	/* Solution CHS:  请确认金板状态。*/
    SP_E_SPAT_LOSS_NO_GS_DATA,
    /* Description ENU: The result of the loss is out of range.*/
    /* Description CHS: 线损的结果超出了范围。*/
    /* Solution ENU:  1. Check whether the gold sample is abnormal;
    2. Check that the test environment is abnormal.*/
    /* Solution CHS:  1. 请检查金板是否有异常；
    2. 请检查测试环境是否有异常。*/
    SP_E_SPAT_LOSS_OUT_OF_RANGE,
    /* Description ENU: The result of the two loss calibration is too large..*/
    /* Description CHS: 两次线损校准的结果相差太大。*/
    /* Solution ENU:  Check whether the clamping of the fixture is abnormal..*/
    /* Solution CHS:  检查夹具的压合是否异常*/
    SP_E_SPAT_LOSS_CONSISTENCE_OUT_OF_RANGE,
	/* Description ENU: Loss data error：Frequency error.*/
	/* Description CHS: Loss数据错误：频率错误。*/
	/* Solution ENU:  Please check golden board status.*/
	/* Solution CHS:  请确认金板状态。*/
    SP_E_SPAT_LOSS_FREQ_IVALID,
    /* Description ENU: Loss table error：Frequency error.*/
    /* Description CHS: Loss数据错误：频率错误。*/
    /* Solution ENU:  Please check loss table.*/
    /* Solution CHS:  请确认设置中频率的配置。线损表中的频率需要包含目标band的整个频率范围，否则可能会导致线损不准确。可以使用默认的配置。*/
    SP_E_SPAT_LOSS_FREQ_TABLE_IVALID,
    /* Description ENU: LTE TX Power is too low*/
    /* Description CHS: LTE 上行功率过低*/
    /* Solution ENU: please check connection of instrument. if it is ok, please contact HW engineer*/
    /* Solution CHS: 请先检查仪器和手机连接是否存在问题。如果没问题，请联系硬件工程师*/
	SP_E_SPAT_LOSS_LTE_TX_TOO_LOW,
    /* Description ENU: LTE TX Power is too high*/
    /* Description CHS: LTE 上行功率过高*/
    /* Solution ENU: please contact HW engineer*/
    /* Solution CHS: 请联系硬件工程师*/
	SP_E_SPAT_LOSS_LTE_TX_TOO_HIGH,
    /* Description ENU: LTE Too many retries in the TX test. Larger probability due to unstable TX power*/
    /* Description CHS: LTE 上行测试重试次数过多，大概率为上行功率不稳定导致*/
    /* Solution ENU: please contact HW engineer*/
    /* Solution CHS: 请联系硬件工程师*/
	SP_E_SPAT_LOSS_LTE_TX_RETRY_FAIL,
    /* Description ENU: LTE Too many retries in the RX test. Larger probability due to unstable RX gain*/
    /* Description CHS: LTE 下行测试重试次数过多，大概率为下行增益不稳定导致*/
    /* Solution ENU: please contact HW engineer*/
    /* Solution CHS: 请联系硬件工程师*/
	SP_E_SPAT_LOSS_LTE_RX_RETRY_FAIL,
	/* Description ENU: The RF Cable loss is out of specified range*/
	/* Description CHS: RF线损超出指定范围*/
	/* Solution ENU: please contact HW engineer*/
	/* Solution CHS: 请联系硬件工程师*/
	SP_E_SPAT_LOSS_LTE_CHECK_FAIL,
    /* Description ENU: LTE RX gain is too low*/
    /* Description CHS: LTE 下行增益过低*/
    /* Solution ENU: Adjust the LTE:RxIndex in the configuration file to increase this value, ranging from 14 to 108. */
    /* Solution CHS: 调整配置文件中LTE:RxIndex, 调大这个值，范围为14～108*/
	SP_E_SPAT_LOSS_LTE_RX_GAIN_TOO_LOW,
    /* Description ENU: LTE RX gain is too high*/
    /* Description CHS: LTE 下行增益过高*/
    /* Solution ENU: Adjust the LTE:RxIndex in the configuration file to decrease this value, ranging from 14 to 108. */
    /* Solution CHS: 调整配置文件中LTE:RxIndex, 调小这个值，范围为14～108*/
	SP_E_SPAT_LOSS_LTE_RX_GAIN_TOO_HIGH,
	/* Description ENU: Check calibration flag failed.*/
	/* Description CHS: 检查校准标志位失败*/
	/* Solution ENU: Do recalibration.*/
	/* Solution CHS:  重新校准。*/
	SP_E_SPAT_CHECK_CAL_FLAG,
    /* Description ENU: Check calibration flag failed.*/
    /* Description CHS: 检测MMI标志位失败。*/
    /* Solution ENU: Pls make sure DUT has passed all MMI test */
    /* Solution CHS:  重新完成MMI测试。*/
    SP_E_SPAT_CHECK_MMI_FLAG,   
    /* Description ENU: SecureBoot is not enabled.*/
    /* Description CHS: SecureBoot没有启用。*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_SECUREBOOT_IS_DISABLE,
    /* Description ENU: TEE is not deployed.*/
    /* Description CHS: TEE没有部署成功。*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_TEE_NOT_DEPLOYED,
    /* Description ENU: Check Aux Volt fail.*/
    /* Description CHS: 检测Aux Volt 失败。*/
    /* Solution ENU: pls make sure DUT has passed ADC Calibration */
    /* Solution CHS:  重新完成ADC测试。*/
    SP_E_SPAT_CHECK_Volt_AUX_Check,
    /* Description ENU: Check FGU Volt fail.*/
    /* Description CHS: 检测 FGU Volt 失败。*/
    /* Solution ENU: pls make sure DUT has passed ADC Calibration */
    /* Solution CHS:  重新完成ADC测试。*/
    SP_E_SPAT_CHECK_Volt_FGU_Check,
    /* Description ENU: Check Charge fail.*/
    /* Description CHS: 检测 Charge Current 失败。*/
    /* Solution ENU:  the DUT has some problems, pls connect HW engineer*/
    /* Solution CHS:  手机充电电流异常，请联系硬件工程师*/
    SP_E_SPAT_CHECK_CRR_Charge_Check,
    /* Description ENU: Check Charge fail.*/
    /* Description CHS: 检测 PowerOn Current 失败。*/
    /* Solution ENU:  the DUT has some problems, pls connect HW engineer*/
    /* Solution CHS:  手机开机电流异常，请联系硬件工程师*/
    SP_E_SPAT_CHECK_CRR_PowerOn_Check,
    /* Description ENU: Check PowerOff fail.*/
    /* Description CHS: 检测 PowerOff Current 失败。*/
    /* Solution ENU:  the DUT has some problems, pls connect HW engineer*/
    /* Solution CHS:  手机关机电流异常，请联系硬件工程师*/
    SP_E_SPAT_CHECK_CRR_PowerOff_Check,
    /* Description ENU: Check DeepSleep fail.*/
    /* Description CHS: 检测 DeepSleep Current 失败。*/
    /* Solution ENU:  the DUT has some problems, pls connect HW engineer*/
    /* Solution CHS:  手机待机电流异常，请联系硬件工程师*/
    SP_E_SPAT_CHECK_CRR_DeepSleep_Check,
    /* Description ENU: Check FGU Volt type fail.*/
    /* Description CHS: 检测 FGU Volt type 失败。*/
    /* Solution ENU: pls make sure DUT has passed ADC Calibration */
    /* Solution CHS:  重新配置FGU类型。*/
    SP_E_SPAT_CHECK_Volt_FGU_Type_Check,
    /* Description ENU: Check FGU Volt type fail.*/
    /* Description CHS: 检测 FGU 电流失败。*/
    /* Solution ENU: pls make sure DUT has passed ADC Calibration */
    /* Solution CHS:  检测手机FGU模块是否正常。*/
    SP_E_SPAT_CHECK_CRR_FGU_Check,
    /* Description ENU: IMEI1 Should Not same With IMEI2.*/
    /* Description CHS: IMEI1和IMEI2 不能相同。*/
    /* Solution ENU: Please Make sure IMEI1 and IMEI2 not the Same */
    /* Solution CHS:  IMEI1和IMEI2 不能相同。*/
    SP_E_SPAT_IMEI1_IMEI2_NOT_THE_SAME,
	/* Description ENU: Only IMEI2 can select from IMEI1.*/
	/* Description CHS: 只有IMEI2可以从IMEI1号段分配。*/
	/* Solution ENU: N/A */
	/* Solution CHS: N/A*/
	SP_E_SPAT_CODES_FROMIMEI1,
	/* Description ENU: The allocation section ran out .*/
	/* Description CHS: 分配的号段用尽了。*/
	/* Solution ENU: Please specify a new section */
	/* Solution CHS: 请指定新的号段*/
	SP_E_SPAT_CODES_ALLOC_FULL,
	/* Description ENU: Cannot find pre assigned code .*/
	/* Description CHS: 找不到预分配的串号。*/
	/* Solution ENU: N/A */
	/* Solution CHS: N/A*/
	SP_E_SPAT_CODES_PRE_FIND,
    /* Description ENU: open database Fail.*/
    /* Description CHS: 打开数据库失败。*/
    /* Solution ENU: please check whether Imei.mdb file exists in Bin/App */
    /* Solution CHS:  检测数据库是否存在,路径: Bin/App。*/
    SP_E_SPAT_WRITEX_OPEN_MDB,

    /* Description ENU: Power supply has only one channel*/
    /* Description CHS: 程控电源只有一路测量通道，无法完成测量任务*/
    /* Solution ENU:  Please change dual-channel power supply*/
    /* Solution CHS:  请更换双通路电源*/
    SP_E_SPAT_SINGLE_CHANNEL_DCS,

    /* Description ENU: ICCID loaded from UE is unmatched with the expected.*/
    /* Description CHS: 从DUT中读取出的ICCID和预设不符合*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_ICCID_UNMATCHED,

    /* Description ENU: Load ICCID fail.*/
    /* Description CHS: 读取ICCID失败*/
    /* Solution ENU:  Insert SIM card*/
    /* Solution CHS:  插入SIM卡*/
    SP_E_SPAT_ICCID_LOAD_ERROR,

    /* Description ENU: Load IMSI fail.*/
    /* Description CHS: 读取IMSI失败*/
    /* Solution ENU:  Insert SIM card*/
    /* Solution CHS:  插入SIM卡*/
    SP_E_SPAT_IMSI_LOAD_ERROR,

    /* Description ENU: Load EID fail.*/
    /* Description CHS: 读取IMSI失败*/
    /* Solution ENU:  Insert SIM card*/
    /* Solution CHS:  插入SIM卡*/
    SP_E_SPAT_EID_LOAD_ERROR,

    /* Description ENU: Initialize VBUS power supply fail.*/
    /* Description CHS: 初始化VBUS程控电源失败*/
    /* Solution ENU:  Check the VBUS GPIB setting (eg: GPIB Addr.) and connection. */
    /* Solution CHS:  检查VBUS程控电源的GPIB设置和连接是否正常*/
    SP_E_SPAT_CURRENT_INIT_VBUS_DCS,

    /* Description ENU: Battery capacity is out of range.*/
    /* Description CHS: 电池电量超出设定范围*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_BATTERY_CAPACITY_OUTOF_RANGE,

	/* Description ENU: Enter mode fails.*/
	/* Description CHS: 进模式失败*/
	/* Solution ENU:  */
	/* Solution CHS:  */
	SP_E_SPAT_ENTER_MODE,
	
	/* Description ENU: Power Saving Mode(PSM) established fail.*/
    /* Description CHS: 无法进入省功耗PSM模式*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_PSM_ESTABLISHED,

    /* Description ENU: NO TAU.*/
    /* Description CHS: 没有检测到TAU*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_NO_TAU,

    /* Description ENU: Check memory(DDR+FLASH) fail.*/
    /* Description CHS: 检查DDR和FLASH失败*/
    /* Solution ENU:  */
    /* Solution CHS:  */
    SP_E_SPAT_CHECK_MEMORY,

    /* Description ENU: Check SIM Card fail.*/
    /* Description CHS: 检查SIM卡失败*/
    /* Solution ENU: Please make sure SIM card has been plugged in.*/
    /* Solution CHS: 请确认SIM卡是否插入*/
    SP_E_SPAT_CHECK_SIM_CARD,

    /* Description ENU: Check TF Card fail.*/
    /* Description CHS: 检查TF卡失败*/
    /* Solution ENU: Please make sure TF card has been plugged in.*/
    /* Solution CHS: 请确认T卡是否插入*/
    SP_E_SPAT_CHECK_T_CARD,

	
} SPAT_ERROR;
///&&&

///$$$
typedef enum
{

	SP_E_GSM_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_GSM),

	/* Description ENU: Afc calibration fails.*/
	/* Description CHS: 频率校准失败。*/
	/* Solution ENU:  Please check crystal..*/
	/* Solution CHS:  请检查晶振。*/
	SP_E_GSM_AFC_FAIL,

	/* Description ENU: Apc calibration fails.*/
	/* Description CHS: 功率校准失败。*/
	/* Solution ENU:  Please do apc scan again, if can not solve the issue, please check power..*/
	/* Solution CHS:  请再次做功率扫描， 如果还不能解决问题，请检查功率。*/
	SP_E_GSM_APC_FAIL,

	/* Description ENU: the gain of RX path fails.*/
	/* Description CHS: 接收通路增益失败。*/
	/* Solution ENU:  Maybe some issues about RX path, confirmed with RF engineer.*/
	/* Solution CHS:  可能接收通路问题，需要和RF工程师确认。*/
	SP_E_GSM_AGC_GAIN_FAIL,

	/* Description ENU: the path loss of channels fails.*/
	/* Description CHS: 信道之间平坦度失败。*/
	/* Solution ENU:  Maybe some issues about flatness of RX channels, confirmed with RF engineer.*/
	/* Solution CHS:  可能接收通路信道平坦度问题，需要和RF工程师确认。*/
	SP_E_GSM_AGC_PATHLOSS_FAIL,

	/* Description ENU: calibration of the temperature sensor fails.*/
	/* Description CHS: 温度传感器校准失败。*/
	/* Solution ENU:  Maybe some issues about DSP, confirmed with DSP and GL1 engineer.*/
	/* Solution CHS:  可能DSP问题，需要和DSP、GL1工程师确认。*/
	SP_E_GSM_TEMPSENSOR_CALI,

	/* Description ENU: GSM FT fails.*/
	/* Description CHS: GSM综测失败。*/
	/* Solution ENU:  please check the performance of DUT.*/
	/* Solution CHS:  请检查手机RF性能。*/
	SP_E_GSM_FT_FAIL,
	/* Description ENU: GSM Power test fails.*/
	/* Description CHS: GSM功率测试失败。*/
	/* Solution ENU:  Please do apc calibration again.*/
	/* Solution CHS:  请重新做GSM APC校准。*/
	SP_E_GSM_POWER,
	/* Description ENU: GSM PVT fails.*/
	/* Description CHS: GSM PVT测试失败。*/
	/* Solution ENU:   Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_GSM_PVT,
	/* Description ENU: GSM FER fails.*/
	/* Description CHS: GSM FER失败。*/
	/* Solution ENU:  Please do AFC calibration again.*/
	/* Solution CHS:  请重新做AFC校准。*/
	SP_E_GSM_FER,
	/* Description ENU: GSM PER fails.*/
	/* Description CHS: GSM PER失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_GSM_PER,
	/* Description ENU: GSM ORFS fails.*/
	/* Description CHS: GSM ORFS失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_GSM_ORFS,
	/* Description ENU: GSM BER fails.*/
	/* Description CHS: GSM综测失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_GSM_BER,
	/* Description ENU: GSM RX level fails.*/
	/* Description CHS: GSM RX level 失败。*/
	/* Solution ENU:  Please do GSM AGC calibration again.*/
	/* Solution CHS:  请重新做GSM AGC校准。*/
	SP_E_GSM_RXL,
	/* Description ENU: EDGE Power test fails.*/
	/* Description CHS: EDGE功率测试失败。*/
	/* Solution ENU:  Please do EDGE apc calibration again.*/
	/* Solution CHS:  请重新做GSM APC校准。*/
	SP_E_EDGE_POWER,
	/* Description ENU: EDGE EVM test fails.*/
	/* Description CHS: EDGE EVM测试失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_EDGE_EVM,
	/* Description ENU: EDGE original offset test fails.*/
	/* Description CHS: EDGE original offset 测试失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_EDGE_ORIGOFF,
	/* Description ENU: EDGE ORFS test fails.*/
	/* Description CHS: EDGE ORFS 测试失败。*/
	/* Solution ENU:  Please check with RF engineer.*/
	/* Solution CHS:  请联系RF工程师确认。*/
	SP_E_EDGE_ORFS,
}SPAT_GSM_ERROR;
typedef enum
{

	SP_E_CDMA_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_CDMA),

	/* Description ENU: C2K start loop fails*/
	/* Description CHS: C2K NST 同步失败。*/
	/* Solution ENU:  1 Check environment eg.waveform 2. check with L1 engineer after getting ARM&DSP log..*/
	/* Solution CHS:  1.请检查环境，例如：仪表波形，仪器版本等。2.请抓取ARM&DSP和L1确认*/
	SP_E_CDMA_START_LOOP_FAIL,

	/* Description ENU: C2K max power test fails*/
	/* Description CHS: C2K最大功率测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  1.请确认是否校准。2.请检查环境。3.请联系RF工程师确认*/
	SP_E_CDMA_MAX_POWER_FAIL,

	/* Description ENU: C2K min power test fails*/
	/* Description CHS: C2K最小功率测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  1.请确认是否校准。2.请检查环境。3.请联系RF工程师确认*/
	SP_E_CDMA_MIN_POWER_FAIL,

	/* Description ENU: C2K OBW test fails*/
	/* Description CHS: C2K OBW测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  请联系RF工程师确认*/
	SP_E_CDMA_OBW_FAIL,

	/* Description ENU: C2K ACPR test fails*/
	/* Description CHS: C2K ACPR测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  请联系RF工程师确认*/
	SP_E_CDMA_ACPR_FAIL,

	/* Description ENU: C2K frequency error test fails*/
	/* Description CHS: C2K 频率误差测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  1.请确认是否校准。2.请联系RF工程师确认*/
	SP_E_CDMA_FER_FAIL,

	/* Description ENU: C2K wave quality test fails*/
	/* Description CHS: C2K wave quality 测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  请联系RF工程师确认*/
	SP_E_CDMA_WAVE_QUALITY_FAIL,

	/* Description ENU: C2K time error test fails*/
	/* Description CHS: C2K time error 测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  请联系RF工程师确认*/
	SP_E_CDMA_TIME_ERR_FAIL,
	/* Description ENU: An exception error occurs during CDMA RF calibration*/
	/* Description CHS: CDMA RF校准过程中发生异常*/
	/* Solution ENU: Please check the log file for detailed information*/
	/* Solution CHS:请检查log文件获取更加详细的信息*/
	SP_E_CDMA_CALI_RF_EXCEPTION,
	/* Description ENU: The selected band to do calibration  is not supported.*/
	/* Description CHS: 需要校准的band不支持*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
	SP_E_CDMA_CALI_NOT_SUPPORT_BAND,
	/* Description ENU: The option param for CDMA calibration  is not supported.*/
	/* Description CHS: 需要校准的band不支持*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
	SP_E_CDMA_CALI_NOT_SUPPORT,
	/* Description ENU: Param for CDMA AGC calibration got from nv are not correct.*/
	/* Description CHS: 从NV中读到的AGC校准参数不正确*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
	SP_E_CDMA_AGC_NVM_CONFIG_ERROR,
	/* Description ENU: Param for CDMA APC HDET calibration got from nv are not correct.*/
	/* Description CHS: 从NV中读到的APC HDET校准参数不正确*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
	SP_E_CDMA_APC_HDET_NVM_CONFIG_ERROR,
	/* Description ENU: Param for CDMA AGC calibration is not correct. Nal config occurs error.*/
	/* Description CHS: AGC校准参数不正确, Nal配置文件出错。*/
	/* Solution ENU: Please check NV file and consult FAE for project information.*/
	/* Solution CHS:检查NV文件，咨询FAE项目的信息。*/
	SP_E_CDMA_AGC_NAL_CONFIG_ERROR,
	/* Description ENU: AGC scan operation failed*/
	/* Description CHS: AGC校准扫描失败*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
	SP_E_CDMA_CALI_AGC_SCAN_FAIL,
	/* Description ENU: The response gain value is out of range for AGC calibration*/
	/* Description CHS: 信道AGC校准的Gain返回值超出了范围*/
	/* Solution ENU: Please check the RF path*/
	/* Solution CHS: 请检查射频通路*/
	SP_E_CDMA_CALI_AGC_GAIN_OUT_OF_RANGE,
	/* Description ENU: The scan result for AGC or APC is invalid.*/
	/* Description CHS: 无效的扫描结果*/
	/* Solution ENU: Rescan or check the log for detailed information to identify the root cause. The following case can result in the failure:
				AGC scan:
				1. The cell power count of sweeping result doesn't match the count of NV config file option.
				2. The required gain ranges couldn't be covered, maybe the minimum cell power optioned in XML file isn't correct or bad rx performance.
				APC scan:
				APT count of NV file option doesn't match the scan power control count.*/
	/* Solution CHS:重新扫描或者查看log文件确认根本原因. 下列原因会导致这个错误发生：
				AGC扫描：
				1. 扫描的信号点数量和NV文件中配置的数量不匹配。
				2. 要求的RX范围不能被覆盖，或许是因为XML文件中最小信号强度配置不正确或者RX性能不好。
				APC 扫描：
				NV文件中配置的APT数量和扫描的功率点的数量不匹配*/
    SP_E_CDMA_CALI_INVALID_SCAN_DATA,
	/* Description ENU: Distance between measured power and the expected power is large*/
	/* Description CHS: 测量不到期望的功率值*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
	SP_E_CDMA_CALI_APC_GET_TARGET_FAIL,
	/* Description ENU: The measured APC power is invalid*/
	/* Description CHS: apc 校准测量到的功率无效*/
	/* Solution ENU: Maybe the unit has reached the saturated status and couldn't be increased or decreased any more, please check the log file to get more information*/
	/* Solution CHS: 可能是因为手机已经达到饱和状态，发射功率无法再调整。请检查log文件获取详细信息*/
	SP_E_CDMA_CALI_APC_INVALID_POWER,
	/* Description ENU: The APC measurement of compensation channels failed*/
	/* Description CHS: apc 校准补偿信道失败*/
	/* Solution ENU: Please check the log file, maybe the root cause is the frequency flatness*/
	/* Solution CHS: 检查log文件，或许是信道平坦度太差引起的，也可能是其它原因*/
	SP_E_CDMA_CALI_APC_SEARCH_COMP_FAIL,
	/* Description ENU: None of the power detect range is valid.*/
	/* Description CHS: Power detect校准所有range的ADC值都超出范围*/
	/* Solution ENU: Please check the detailed info from log file, and consult RF for professional suggest!*/
	/* Solution CHS: 检查log文件，检查rf通路，咨询rf专家的建议*/
	SP_E_CDMA_CALI_HDET_RANGE_LINEARITY_FAIL,

	/* Description ENU: C2K frame error  test fails*/
	/* Description CHS: C2K 误帧率测试失败。*/
	/* Solution ENU:  Please check with RF engineer..*/
	/* Solution CHS:  请联系RF工程师确认*/
	SP_E_CDMA_FRAME_ERR_FAIL,

}SPAT_CDMA_ERROR;
///&&&

///$$$
typedef enum
{
	SP_E_DMR_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_DMR),

	/* Description ENU: Afc calibration fails.*/
	/* Description CHS: 频率校准失败。*/
	/* Solution ENU:  Please check crystal..*/
	/* Solution CHS:  请检查晶振。*/
	SP_E_DMR_AFC_FAIL,
	
	/* Description ENU: Apc calibration fails.*/
	/* Description CHS: 功率校准失败。*/
	/* Solution ENU:  please check power..*/
	/* Solution CHS:  请检查功率。*/
	SP_E_DMR_APC_FAIL,
	
	/* Description ENU: the gain of RX path fails.*/
	/* Description CHS: 接收通路增益失败。*/
	/* Solution ENU:  Maybe some issues about RX path, confirmed with RF engineer.*/
	/* Solution CHS:  可能接收通路问题，需要和RF工程师确认。*/
	SP_E_DMR_AGC_FAIL,

	/* Description ENU: DMR FT fails.*/
	/* Description CHS: DMR综测失败。*/
	/* Solution ENU:  please check the performance of DMR.*/
	/* Solution CHS:  请检查DMR性能。*/
	SP_E_DMR_FT_FAIL,

	/* Description ENU: DMR LOSS fails.*/
	/* Description CHS: DMR线损失败。*/
	/* Solution ENU:  Please check the power of DMR.*/
	/* Solution CHS:  请检查DMR发射功率。*/
	SP_DMR_LOSS_FAIL,
}SPAT_DMR_ERROR;
///&&&

typedef enum
{
	SP_E_REPEATER_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_REPEATER),

	/* Description ENU: Repeater GSM APC test fails.*/
	/* Description CHS: GSM APC校准失败。*/
	/* Solution ENU:  Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS:  请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_APC_FAIL,

	/* Description ENU: Repeater GSM AGC test fails.*/
	/* Description CHS: GSM AGC校准失败。*/
	/* Solution ENU:  Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS:  请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_AGC_FAIL,

	/* Description ENU: Repeater GSM LO 校准 fails.*/
	/* Description CHS: GSM LO 校准失败。*/
	/* Solution ENU:  Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS:  请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_LOCal_FAIL,

	/* Description ENU: Repeater GSM Gain test fails.*/
	/* Description CHS: 转发GSM增益测试失败。*/
	/* Solution ENU:  Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS:  请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_GAIN_TEST_FAIL,

	/* Description ENU: Lo test fails.*/
	/* Description CHS: Lo测试失败。*/
	/* Solution ENU:  Please re-do LO calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS:   请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_LO_TEST_FAIL,

	/* Description ENU: Mirror power test fails.*/
	/* Description CHS: 镜像功率测试失败。*/
	/* Solution ENU: Please re-do LO calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS: 请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_MIRR_TEST_FAIL,

	/* Description ENU: SNR test fails.*/
	/* Description CHS: SNR测试失败。*/
	/* Solution ENU: Please check RX path,if can't solve it, please contact RF engineer ..*/
	/* Solution CHS: 请检查RX通路，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_SNR_FAIL,

	/* Description ENU: EVM test fails.*/
	/* Description CHS: EVM测试失败。*/
	/* Solution ENU: Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS: 请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_EVM_FAIL,

	/* Description ENU: ACLR test fails.*/
	/* Description CHS: ACLR测试失败。*/
	/* Solution ENU: Please re-do calibration. if can't solve it, please contact RF engineer ..*/
	/* Solution CHS: 请重新校准，如不能解决请联系RF工程师。*/
	SP_E_REPEATER_ACLR_FAIL,

}SPAT_REPEATER_ERROR;

///$$$
typedef enum
{
    SP_E_PHONE_INVALID_PARAMETER   = makeResultCode(MODULE_PHONE, SP_E_INVALID_PARAMETER),
    SP_E_PHONE_NOT_SUPPORTED       = makeResultCode(MODULE_PHONE, SP_E_NOT_SUPPORTED),
    SP_E_PHONE_POINTER             = makeResultCode(MODULE_PHONE, SP_E_POINTER),
    SP_E_PHONE_TIMEOUT             = makeResultCode(MODULE_PHONE, SP_E_TIMEOUT),
    SP_E_PHONE_INVALID_HANDLE      = makeResultCode(MODULE_PHONE, SP_E_HANDLE),
    SP_E_PHONE_ALLOC_MEMORY        = makeResultCode(MODULE_PHONE, SP_E_ALLOC_MEMORY),
    SP_E_PHONE_CREATE_OBJECT       = makeResultCode(MODULE_PHONE, SP_E_CREATE_OBJECT),
    SP_E_PHONE_BUFFER_TOO_SMALL    = makeResultCode(MODULE_PHONE, SP_E_BUFFER_TOO_SMALL),
    SP_E_PHONE_ASSERTED            = makeResultCode(MODULE_PHONE, SP_E_DUT_ASSERT),
    SP_E_PHONE_OPEN_FILE           = makeResultCode(MODULE_PHONE, SP_E_OPEN_FILE),
    SP_E_PHONE_FILE_IO             = makeResultCode(MODULE_PHONE, SP_E_FILE_IO),

    SP_E_PHONE_BASE_ERROR = MODULE_BASE_ERROR(MODULE_PHONE),

	/* Description ENU: Open device fail*/
	/* Description CHS: 打开设备失败*/
	/* Solution ENU: If UART, make sure the port is not open*/
	/* Solution CHS: 若设备通过串口连接，请确认串口没有被占用*/
    SP_E_PHONE_OPEN_DEVICE,

	/* Description ENU: Device has not been open yet*/
	/* Description CHS: 尚未打开设备*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_DEVICE_NOT_OPEN,

	/* Description ENU: Create a thread failed*/
	/* Description CHS: 开启线程失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_THREAD_START,

	/* Description ENU: Incorrect DIAG response package length*/
	/* Description CHS: DIAG命令数据返回长度不正确*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_INVALID_LENGTH,

	/* Description ENU: Incorrect CRC*/
	/* Description CHS: CRC校验失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_INVALID_CRC,

	/* Description ENU: No response*/
	/* Description CHS: DIAG命令无应答*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_NO_RESPONSE,

	/* Description ENU: Invalid state of response package*/
	/* Description CHS: DIAG命令应答数据包的状态数据不正确*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_INVALID_STATE,

	/* Description ENU: Send DIAG command failed*/
	/* Description CHS: 发送DIAG命令失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_SEND_DATA,

	/* Description ENU: Invalid data of DIAG response package*/
	/* Description CHS: DIAG命令回复包内数据不正确*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_INVALID_DATA,

	/* Description ENU: SEBER is under testing*/
	/* Description CHS: SEBER测试未完成*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_SEBER_UNDER_TESTING,

	/* Description ENU: Start a observer failed*/
	/* Description CHS: 创建监控任务失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_PHONE_OBSERVER_START,

    /* Description ENU: This is a golden sample*/
    /* Description CHS: 当前测试的主板是金板*/
    /* Solution ENU: GoldenSample forbids to be re-calibrated*/
    /* Solution CHS: 金板通常用于线损校准，禁止重新校准*/
    SP_E_PHONE_GOLDEN_SAMPLE,

    /* Description ENU: Unknown PhaseCheck data*/
    /* Description CHS: 未知的PHASECHECK数据格式*/
    /* Solution ENU: Please initialize the PHASECHECK first*/
    /* Solution CHS: 请首先对手机内的PHASECHECK数据区域进行初始化*/
    SP_E_PHONE_INVALID_PHASECHECK_MAGIC_NUMBER,

	/* Description ENU: AP file status invalid*/
	/* Description CHS: AP文件状态异常*/
	/* Solution ENU: Please check AP file status*/
	/* Solution CHS: 请检查AP文件的状态*/
	SP_E_PHONE_AP_INVALID_STATUS,

    /* Description ENU: AT command fail */
    /* Description CHS: AT命令执行失败 */
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_PHONE_AT_EXECUTE_FAIL,
	
    /* Description ENU: Invalid SN length */
    /* Description CHS: SN长度不正确 */
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_PHONE_INVALID_SN_LENGTH
	
} SP_PHONE_ERROR;
///&&&

///$$$
typedef enum
{
    SP_E_GPIB_INVALID_PARAMETER = makeResultCode(MODULE_GPIB, SP_E_INVALID_PARAMETER),
    SP_E_GPIB_NOT_SUPPORT       = makeResultCode(MODULE_GPIB, SP_E_NOT_SUPPORTED),
    SP_E_GPIB_BASE_ERROR        = MODULE_BASE_ERROR(MODULE_GPIB),
    /* Description ENU: open device failed*/
	/* Description CHS: 打开设备失败*/
	/* Solution ENU: Please check tool setting, and make sure the device is connected currently*/
	/* Solution CHS: 请检查工具设定，并确认设备已经被正确的连接了*/
    SP_E_GPIB_OPEN,
    /* Description ENU: Source code issue. The device is not opened*/
	/* Description CHS: 代码问题。设备并没有被打开*/
	/* Solution ENU: Please send and receive command when you have confirmed that the device had already opened.*/
	/* Solution CHS: 请确认设备已经被打开后，再收发指令*/
    SP_E_GPIB_NOT_OPEN,
    /* Description ENU: Send GPIB command failed*/
	/* Description CHS: 发送GPIB指令失败*/
	/* Solution ENU: Please check instrument and GPIB card.*/
	/* Solution CHS: 请检查设备和GPIB卡*/
    SP_E_GPIB_SEND,                             // Send command fails
    /* Description ENU: Receive GPIB command failed*/
	/* Description CHS: 接受GPIB指令失败*/
	/* Solution ENU: Please check instrument and GPIB card.*/
	/* Solution CHS: 请检查设备和GPIB卡*/
    SP_E_GPIB_RECV,                             // Receive response fails
    /* Description ENU: Get or set property failed*/
	/* Description CHS: 设置或者取得属性时失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_GPIB_ATTR                              // Put or get attribute fails

}E_GPIB_ERROR_CODE;
///&&&

///$$$
typedef enum
{
    SP_E_FRAMEWORK_INVALID_PARAMETER = makeResultCode(MODULE_FRAMEWORK, SP_E_INVALID_PARAMETER),
    SP_E_FRAMEWORK_NOT_SUPPORT       = makeResultCode(MODULE_FRAMEWORK, SP_E_NOT_SUPPORTED),
    SP_E_FRAMEWORK_INVALID_HANDLE    = makeResultCode(MODULE_FRAMEWORK, SP_E_HANDLE),
    SP_E_FRAMEWORK_CREATE_OBJECT     = makeResultCode(MODULE_FRAMEWORK, SP_E_CREATE_OBJECT),

    SP_E_FRAMEWORK_BASE_ERROR        = MODULE_BASE_ERROR(MODULE_FRAMEWORK),

	/* Description ENU: Framework is not started yet*/
	/* Description CHS: Framework尚未被初始化*/
	/* Solution ENU: Please invoke Startup API first*/
	/* Solution CHS: 请先调用Startup接口对Framework初始化*/
    SP_E_FRAMEWORK_NOT_STARTUP,

	/* Description ENU: Load SpatLib library failed*/
	/* Description CHS: 加载SpatLib驱动库失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_FRAMEWORK_LOAD_SPATLIB,

	/* Description ENU: Build action list failed*/
	/* Description CHS: 创建和加载测试序列失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_FRAMEWORK_BUILD_ACTION,

	/* Description ENU: Initialize environment failed*/
	/* Description CHS: 初始化测试环境失败*/
	/* Solution ENU: Please check equipment configuration and connection*/
	/* Solution CHS: 请检查仪器设置，尝试使用NIMAX测试仪器连接是否正常*/
    SP_E_FRAMEWORK_INIT_ENVIRONMENT,
} SPFW_ERROR;
///&&&

///$$$
typedef enum
{
    SP_E_ENGINE_INVALID_PARAMETER   = makeResultCode(MODULE_ENGINE, SP_E_INVALID_PARAMETER),
    SP_E_ENGINE_NOT_SUPPORTED       = makeResultCode(MODULE_ENGINE, SP_E_NOT_SUPPORTED),
    SP_E_ENGINE_INVALID_HANDLE      = makeResultCode(MODULE_ENGINE, SP_E_HANDLE),
    SP_E_ENGINE_TIME_OUT            = makeResultCode(MODULE_ENGINE, SP_E_TIMEOUT),
    SP_E_ENGINE_INVALID_POINTER     = makeResultCode(MODULE_ENGINE, SP_E_POINTER),
    SP_E_ENGINE_CREATE_OBJECT       = makeResultCode(MODULE_ENGINE, SP_E_CREATE_OBJECT),
    SP_E_ENGINE_ALLOC_MEMORY        = makeResultCode(MODULE_ENGINE, SP_E_ALLOC_MEMORY),

    SP_E_ENGINE_BASE_ERROR          = MODULE_BASE_ERROR(MODULE_ENGINE),

	/* Description ENU: Engine lockup failed*/
	/* Description CHS: 请求资源失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_ENGINE_RC_LOCKUP,

	/* Description ENU: Engine unlock failed*/
	/* Description CHS: 释放资源失败*/
	/* Solution ENU: */
	/* Solution CHS: */
    SP_E_ENGINE_RC_UNLOCK
} ENGINE_ERROR;
///&&&

///$$$
typedef enum
{
    SP_E_SPDB_INVALID_PARAMETER = makeResultCode(MODULE_SPDB, SP_E_INVALID_PARAMETER),
    SP_E_SPDB_NOT_SUPPORT       = makeResultCode(MODULE_SPDB, SP_E_NOT_SUPPORTED),
    SP_E_SPDB_INVALID_HANDLE    = makeResultCode(MODULE_SPDB, SP_E_HANDLE),
    SP_E_SPDB_CREATE_OBJECT     = makeResultCode(MODULE_SPDB, SP_E_CREATE_OBJECT),
    SP_E_SPDB_TIMEOUT           = makeResultCode(MODULE_SPDB, SP_E_TIMEOUT),
    SP_E_SPDB_INVALID_POINTER   = makeResultCode(MODULE_SPDB, SP_E_POINTER),
    SP_E_SPDB_ALLOC_MEMORY      = makeResultCode(MODULE_SPDB, SP_E_ALLOC_MEMORY),
    SP_E_SPDB_SYSTEM_EXCEPTION  = makeResultCode(MODULE_SPDB, SP_E_SYSTEM_EXCEPTION),

    SP_E_SPDB_BASE_ERROR        = MODULE_BASE_ERROR(MODULE_SPDB),

    /* Description ENU: MES operation fail. */
    /* Description CHS: MES操作失败！ */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_FAIL,

    /* Description ENU: An exception condition detected by COM object (Example: ADO). */
    /* Description CHS: COM组件（比如：ADO）调用出现异常。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_COM_EXCEPTION,

    /* Description ENU: Cannot connect to MES database server. */
    /* Description CHS: 无法连接到MES数据库服务器。 */
    /* Solution ENU: Check the MES connection information. */
    /* Solution CHS: 请检查MES数据库服务器的信息输入是否正确 */
    SP_E_SPDB_SERVER_CONNECT,

    /* Description ENU: No record is returned while inserting or querying data from MES.  */
    /* Description CHS: 插入或查询MES数据库数据失败。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error.  */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_SQL_0_ROW,

    /* Description ENU: MES server is disconnected. */
    /* Description CHS: MES数据库服务器已断开连接。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_DISCONNECTED,

    /* Description ENU: User of MES not exists. */
    /* Description CHS: 输入的MES数据库用户不存在。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_USER_NOT_EXIST,

    /* Description ENU: The password of MES user is not correct. */
    /* Description CHS: 输入的MES数据库用户密码不正确。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_INCORRECT_PASSWORD,

    /* Description ENU: Fail to open a MES session. */
    /* Description CHS: 开启MES会话失败。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_OPEN_SESSION,

    /* Description ENU: Fail to initiate a MES test process. */
    /* Description CHS: 初始化MES测试任务失败。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_START_TEST,

    /* Description ENU: The batch not exists. */
    /* Description CHS: 工单不存在。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_BATCH_NOT_EXIST,

    /* Description ENU: Invalid MES session. */
    /* Description CHS: 无效的MES会话。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_INVALID_SESSION,

    /* Description ENU: Station not exists. */
    /* Description CHS: 测试站位不存在。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_STATION_NOT_EXIST,

    /* Description ENU: Previous station not pass. */
    /* Description CHS: 前一个测试站位测试未通过。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_PRESTATION_FAIL,

    /* Description ENU: Previous station has not been tested yet. */
    /* Description CHS: 前一个测试站位测试未测试。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_PRESTATION_UNTEST,

    /* Description ENU: Invalid SN. */
    /* Description CHS: 输入的SN号无效。 */
    /* Solution ENU: Check the <Trace.Log> to find the detail description of this error. */
    /* Solution CHS: 请查看 <Trace.Log> 文件获得该错误的详细描述。 */
    SP_E_SPDB_INVALID_SN,

    /* Description ENU: Input SN is locked. */
    /* Description CHS: 输入的SN号已被锁定。 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_SN_LOCKED,

    /* Description ENU: Cannot disconnect server */
    /* Description CHS: 断开服务器连接失败 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_DISCONNECT_SERVER_FAIL,

    /* Description ENU: Upload data to server fail */
    /* Description CHS: 上传数据到服务器失败 */
    /* Solution ENU: Please contact with the administrator of MES database. */
    /* Solution CHS: 请联系MES数据库管理员。 */
    SP_E_SPDB_UPLOAD_DATA_FAIL

} SPDB_ERROR;
///&&&

///$$$
typedef enum
{
    SP_E_WCDMA_CALI_BASE = MODULE_BASE_ERROR(MODULE_WCDMA_CALI),
    /* Description ENU: HDET value is exception.*/
    /* Description CHS: HDET的值异常，功率大的HDET值应该比功率小的HDET值大，当前的结果相反*/
    /* Solution ENU: There may be problems with the attenuation network in the hardware, and you can try to debug the matching solution.*/
    /* Solution CHS: 可能硬件中衰减网络有问题，可以尝试调试匹配解决。*/
    SP_E_WCDMA_HDET_CHECK,
    /* Description ENU: Gain index is out of range.*/
    /* Description CHS: Gain index超出了最大值。*/
    /* Solution ENU: Low gain power value is low, resulting in gain index calculation beyond the maximum allowable range, you can use FullScan scan TX performance confirmation.*/
    /* Solution CHS: 可能low gain的功率值偏低，导致gain index推算超出了最大允许的范围，可以使用FullScan扫描TX的性能确认。*/
    SP_E_WCDMA_APC_GAIN_INDEX_OVERFLOW,
    /* Description ENU: The version of AGC Gain Table does not match.*/
    /* Description CHS: AGC Gain Table的版本不匹配。*/
    /* Solution ENU: First check the NV configuration, w_cal_config-> hdt_config-> flag-> map bit5 is set to 1, if set 1 will not check the error, AGC gain table version by the phone side control. Please find DSP / RF confirmation for this bit value.
    If you can not set it, change the version of gain table in the configuration file (CALPARAM.ini).*/
    /* Solution CHS: 首先检查NV的配置，w_cal_config->hdt_config->flag->map的bit5是否置1，如果置1的话不会检查该错误，AGC gain table的版本由手机侧控制。是否可以置1请找DSP/RF确认。
    如果不能置1的话，请在配置文件（CALPARAM.ini）中修改gain table的版本。*/
    SP_E_WCDMA_RX_GAIN_VERSION_MISMATCH,
    /* Description ENU: HDET high gain and middle gain of the two sections of the effective interval does not overlapped.*/
    /* Description CHS: HDET的高增益和中增益两段的有效区间没有重合点。*/
    /* Solution ENU: Check the HDET attenuation network, which may be high gain prematurely saturated.*/
    /* Solution CHS: 检查HDET的衰减网络，可能高增益过早的饱和了。*/
    SP_E_WCDMA_HDET_NO_OVERLAPPED,
    /* Description ENU: Three sections of the HDET don't include maximum power.*/
    /* Description CHS: HDET三段range没有一段是包含最大功率的。*/
    /* Solution ENU: Check the HDET attenuation network, which may be prematurely saturated.*/
    /* Solution CHS: 检查HDET的衰减网络，可能过早的饱和了。*/
    SP_E_WCDMA_HDET_FIND_RANGE,
    /* Description ENU: The IRR results read from the phone are out of range.*/
    /* Description CHS: 手机中读到的IRR结果超出范围了。*/
    /* Solution ENU: There may be a problem with the hardware or DSP, need to find RF / DSP confirmation.*/
    /* Solution CHS: 可能硬件或者DSP出了问题，需要找RF/DSP确认。*/
    SP_E_WCDMA_IRR_FAIL,
    /* Description ENU: Get the maximum number of calibration points supported by the instrument is exception.*/
    /* Description CHS: 获取仪器支持的最大校准点数出错。*/
    /* Solution ENU: Add the configuration of the wcdma quick calibration points in the library.*/
    /* Solution CHS: 仪器库中增加对wcdma快速校准点数的配置。*/
    SP_E_WCDMA_LOAD_INS_SETTING,
    /* Description ENU: Reading NV parameters from phone failed.*/
    /* Description CHS: 从手机中读取NV参数失败。*/
    /* Solution ENU: USB driver version update, communication environment to confirm, there may be eng pc module processing problems.*/
    /* Solution CHS: USB驱动版本更新，通讯环境确认，也有可能是eng pc模块处理有问题。*/
    SP_E_WCDMA_LOAD_NV,
    /* Description ENU: Adjust AGC gain index failed.*/
    /* Description CHS: 调整AGC gain index失败。*/
    /* Solution ENU: Check the hardware RX path.*/
    /* Solution CHS: 检查硬件RX通路。*/
    SP_E_WCDMA_IRR_TUNE_INDEX,
    /* Description ENU: Failure to search for target power in burst mode.*/
    /* Description CHS: 强发模式下搜索目标功率失败。*/
    /* Solution ENU: Check the linearity of the transceiver.*/
    /* Solution CHS: 检查transceiver的线性度。*/
    SP_E_WCDMA_APC_SCAN,
    /* Description ENU: The maximum power of calibration configured in the Download NV or configure file exceeds the configuration of the PA in the calibration NV.*/
    /* Description CHS: Download NV中或者configure文件中配置的校准最大功率超过了校准NV中PA的配置。*/
    /* Solution ENU: Check the NV configuration and Configure the file settings.*/
    /* Solution CHS: 检查NV配置以及Configure文件设置。*/
    SP_E_WCDMA_MAX_PWR_SETTING,
    /* Description ENU: The maximum power after calibration is less than the maximum power configured in the calibration NV.*/
    /* Description CHS: 校准后的最大功率值小于校准NV中配置的最大功率。*/
    /* Solution ENU: Check the hardware path, power is low.*/
    /* Solution CHS: 检查硬件通路，手机功率偏低。*/
    SP_E_WCDMA_APC_MAX_PWR,
    /* Description ENU: After the APC calibration gain index is abnormal, the high power gain index should be less than the small power gain index.*/
    /* Description CHS: APC校准后的gain index异常，大功率的gain index应该小于小功率的gain index。*/
    /* Solution ENU: Check the hardware path.*/
    /* Solution CHS: 检查硬件通路。*/
    SP_E_WCDMA_APC_CHECK,
    /* Description ENU: Gain power is not linear.*/
    /* Description CHS: 功率不线性。*/
    /* Solution ENU: Check the linearity of the transceiver.*/
    /* Solution CHS: 检查transceiver的线性度。*/
    SP_E_WCDMA_APC_GAIN_PWR,
    /* Description ENU: The RSSI value read from the phone is out of range.*/
    /* Description CHS: 从手机读到的RSSI值超出范围了。*/
    /* Solution ENU: Check the hardware RX path.*/
    /* Solution CHS: 检查硬件RX通路。*/
    SP_E_WCDMA_AGC_CHECK,
    /* Description ENU: The RSSI value read from the phone is out of range.*/
    /* Description CHS: 从手机读到的RSSI值超出范围了。*/
    /* Solution ENU: Check the hardware DIV path.*/
    /* Solution CHS: 检查硬件DIV通路。*/
    SP_E_WCDMA_DIV_CHECK,
	/* Description ENU: WCDMA APC Two Section Power have no repeat points.*/
	/* Description CHS: WCDMA APC两段功率没有重合点。*/
	/* Solution ENU: Check the hardware of WCDMA APC.*/
	/* Solution CHS: 检查硬件WCDMA APC通路。*/
	SP_E_WCDMA_APC_SECTION_REPEAT,
	/* Description ENU: WCDMA APC Max Power's Gain Index must in first section.*/
	/* Description CHS: WCDMA APC 最大功率的Gain Index必须在第一段。*/
	/* Solution ENU: Check the hardware of WCDMA APC.*/
    /* Solution CHS: 如果是DCDC供电，可以降低HPM下的供电电压，NV中可以直接配置；如果不同信道间功率差异很大，还需要优化一下匹配收敛;如果是VBAT供电，要尽量把收敛调最优，再在PA输入端加合适的衰减网络。*/
	SP_E_WCDMA_APC_MAX_INDEX,
    /* Description ENU: WCDMA max power of calibration is out of range.*/
    /* Description CHS: WCDMA 校准的最大功率超出范围。*/
    /* Solution ENU: Contact rf engineer to check rf performace.*/
    /* Solution CHS: 该错误是校准后verify失败，需要RF确认手机的功率是否稳定。*/
    SP_E_WCDMA_APC_VERIFY,
    /* Description ENU: WCDMA rssi of calibration is out of range.*/
    /* Description CHS: WCDMA 校准的RSSI有异常。*/
    /* Solution ENU: Contact rf engineer to check rf performace.*/
    /* Solution CHS: 手机连续两次测到的rssi值不一致。*/
    SP_E_WCDMA_AGC_VERIFY,
    /* Description ENU: The band seleced can not found in the download nv.*/
    /* Description CHS: 下载nv不支持该band。*/
    /* Solution ENU: Confirm download nv.*/
    /* Solution CHS: 确认下载nv中的band配置。*/
    SP_E_WCDMA_DOWNLOAD_NV_BAND_CHECK,
    /* Description ENU: There has no room for selected band in the band information.*/
    /* Description CHS: 校准nv的bandinfor没有空间可以存储该band。*/
    /* Solution ENU: Confirm calibration nv.*/
    /* Solution CHS: 确认校准nv中的bandinfor。*/
    SP_E_WCDMA_CAL_NV_BAND_CHECK,
}ERROR_CODE_WCDMA_CALI_E;
///&&&

///$$$
typedef enum
{
	SP_E_WCN_BASE_ERROR        = MODULE_BASE_ERROR(MODULE_WCN_FT),
	/* Description ENU: Failed to enter WCN test mode.*/
	/* Description CHS: 进入WCN测试模式失败。*/
	/* Solution ENU: Check the SW version and confirm with SW engineer whether WCN Nonsignal measurement is supported.*/
	/* Solution CHS: 检查软件版本并和软件工程师确认WCN非信令测试是否支持。*/
	SP_E_WCN_MODE_ERROR, 
	/* Description ENU: The mac writed is not consistent with the read .*/
	/* Description CHS: 写入的mac与读取的不一致。*/
	/* Solution ENU: Check the software.*/
	/* Solution CHS: 检查软件是否存在问题。*/
	SP_E_WCN_MAC_VERIFY,   
	/* Description ENU: Efuse is full, can not write new data .*/
	/* Description CHS: Efuse 已写满，没有空间写入新的数据。*/
	/* Solution ENU: N/A.*/
	/* Solution CHS: N/A.*/
	SP_E_WCN_EFUSE_FULL, 
	/* Description ENU: Select write efuse should select wcn cal or input mac actions.*/
	/* Description CHS: 写EFUSE之前需要先做校准或者输入MAC地址*/
	/* Solution ENU: Select wcn cal or input mac actions .*/
	/* Solution CHS: 勾选wcn校准或者输入mac地址的action.*/
	SP_E_WCN_CAL_NODO, 
	/* Description ENU: The afc dac writed is not consistent with the read .*/
	/* Description CHS: 写入的afc dac与读取的不一致。*/
	/* Solution ENU: Check the software.*/
	/* Solution CHS: 检查软件是否存在问题。*/
	SP_E_WCN_DAC_VERIFY, 
	/* Description ENU: Failed to send AT command.*/
	/* Description CHS: 发送AT命令失败。*/
	/* Solution ENU: Check the communication path, this issue maybe caused by hardware such as bad USB cable.*/
	/* Solution CHS: 检查通讯的线路，可能是硬件连接引起的，比如坏的USB线。*/
	SP_E_WCN_ATCMD_ERROR,   
	/* Description ENU: Failed to load XML file.*/
	/* Description CHS: 加载xml配置文件失败。*/
	/* Solution ENU: The file is unformulated.*/
	/* Solution CHS: XML文件不符合规范。*/
	SP_E_WCN_BT_INVALID_XML_CONFIG,
	/* Description ENU: The input parameter is invalid or null.*/
	/* Description CHS: 输入的参数无效或者为空。*/
	/* Solution ENU: Please check whether the parameter in the XML file is correct.*/
	/* Solution CHS:检查xml文件中的参数配置是否正确。*/
	SP_E_WCN_BT_INVALID_PARAMETER, 
	/* Description ENU: The input parameter is invalid or null. The valid range is 0~65535, where 0 means continous*/
	/* Description CHS: 输入的参数无效，有效范围为0~65535。*/
	/* Solution ENU: Please check whether the parameter in the XML file is correct. Or the command is invalid, please consult SW engineer*/
	/* Solution CHS:检查xml文件中的参数配置是否正确,或者at 命令无效，请咨询软件工程师。*/
	SP_E_WCN_BT_RX_FRAME_PACKET_OPTION_FAILED, 
	/* Description ENU: The response result is invalid.*/
	/* Description CHS: 返回的测试结果无效。*/
	/* Solution ENU: DUT doesn't work well, please contact RF engineer to analyze.*/
	/* Solution CHS: 可能手机有问题，请给RF工程师分析。*/
	SP_E_WCN_BT_INVALID_RESULT, 
	/* Description ENU: The sensitivity performance is bad.*/
	/* Description CHS: 灵敏度性能差。*/
	/* Solution ENU: Bad RF performance, if the measurement environment is good, please contact RF engineer to analyze.*/
	/* Solution CHS: 射频性能差，如果测试环境没问题，请给RF工程师分析。*/
	SP_E_WCN_BT_PER_INVALID,  
	/* Description ENU: The sensitivity performance is bad.*/
	/* Description CHS: 灵敏度性能差。*/
	/* Solution ENU: Bad RF performance, if the measurement environment is good, please contact RF engineer to analyze.*/
	/* Solution CHS: 射频性能差，如果测试环境没问题，请给RF工程师分析。*/
	SP_E_WCN_BT_RX_ERROR,
	/* Description ENU: Invalid parameters*/
	/* Description CHS: 无效的参数*/
	/* Solution ENU: Check the parameter loaded from config file*/
	/* Solution CHS: 检查配置文件的参数*/
	SP_E_WCN_GPS_INVALID_PARAMETER,
	/* Description ENU: Failed to enter GPS test mode.*/
	/* Description CHS: 进入GPS测试模式失败。*/
	/* Solution ENU: Check the communication path, this issue maybe caused by hardware such as bad USB cable.*/
	/* Solution CHS: 检查通讯的线路，可能是硬件连接引起的，比如坏的USB线。*/
	SP_E_WCN_GPS_MODE_ERROR,
	/* Description ENU: Failed to send AT command.*/
	/* Description CHS: 发送AT命令失败。*/
	/* Solution ENU: Check the communication path, this issue maybe caused by hardware such as bad USB cable.*/
	/* Solution CHS: 检查通讯的线路，可能是硬件连接引起的，比如坏的USB线。*/
	SP_E_WCN_GPS_SNR_CMD_ERROR,
	/* Description ENU: Failed to send AT command.*/
	/* Description CHS: 发送AT命令失败。*/
	/* Solution ENU: Check the communication path, this issue maybe caused by hardware such as bad USB cable.*/
	/* Solution CHS: 检查通讯的线路，可能是硬件连接引起的，比如坏的USB线。*/
	SP_E_WCN_GPS_C2N_CMD_ERROR,
	/* Description ENU: Failed to fetch RX packet data.*/
	/* Description CHS: 获取RX数据包失败。*/
	/* Solution ENU: Please contact RF engineer to analyze.*/
	/* Solution CHS: 可能手机有问题，请给RF工程师分析。*/
	SP_E_WCN_GPS_SNR_ERROR,
	/* Description ENU: Failed to fetch Clock Drift result.*/
	/* Description CHS: 获取GPS时钟漂移失败。*/
	/* Solution ENU: Please contact RF engineer to analyze.*/
	/* Solution CHS: 可能手机有问题，请给RF工程师分析。*/
	SP_E_WCN_GPS_CLKDRIFT_ERROR,
	/* Description ENU: Failed to send AT command.*/
	/* Description CHS: 发送AT命令失败。*/
	/* Solution ENU: Check the communication path, this issue maybe caused by hardware such as bad USB cable.*/
	/* Solution CHS: 检查通讯的线路，可能是硬件连接引起的，比如坏的USB线。*/
	SP_E_WCN_WLAN_ATCMD_ERROR,
	/* Description ENU: Failed to load Wlan XML file.*/
	/* Description CHS: 加载Wlan xml配置文件失败。*/
	/* Solution ENU: The file is unformulated.*/
	/* Solution CHS: XML文件不符合规范。*/
	SP_E_WCN_WLAN_INVALID_XML_CONFIG,
	/* Description ENU: The input parameter is invalid or null.*/
	/* Description CHS: 输入的参数无效或者为空。*/
	/* Solution ENU: Please check whether the parameter optioned in the XML file is valid.*/
	/* Solution CHS:检查xml文件中的参数配置是否正确。*/
	SP_E_WCN_WLAN_INVALID_PARAMETER,
	/* Description ENU: The response result is invalid.*/
	/* Description CHS: 返回的测试结果无效。*/
	/* Solution ENU: Maybe DUT is broken, please contact RF engineer to analyze.*/
	/* Solution CHS: 可能手机有问题，请给RF工程师分析。*/
	SP_E_WCN_WLAN_INVALID_RESULT,
	/* Description ENU: The response PER value is invalid.*/
	/* Description CHS: 返回的PER测试结果无效。*/
	/* Solution ENU: Bad RF performance, please contact RF engineer to analyze.*/
	/* Solution CHS: 射频性能差，请给RF工程师分析。*/
	SP_E_WCN_WLAN_PER_INVALID,
	/* Description ENU: Sets up VSA for data capturing failed.*/
	/* Description CHS: 设置VSA抓取测试数据失败。*/
	/* Solution ENU: For VSA to work optimally with the input signal, set rfAmplDb to the peak power of the input signal.*/
	/* Solution CHS: 请检查输入参数：测量信道，输入参考电平是否正确。*/
	SP_E_RF_WCN_VSA_FAILED,
	/* Description ENU: Perform measurement failed.*/
	/* Description CHS: 执行测量失败。*/
	/* Solution ENU: Maybe poor DUT performance or RF connection error.*/
	/* Solution CHS: DUT性能差或者射频连接故障。*/
	SP_E_RF_WCN_CAPTURE_FAILED,
	/* Description ENU: Fetch measurement result power failed.*/
	/* Description CHS: 获取功率的测量值失败。*/
	/* Solution ENU: Maybe poor DUT performance or RF connection error.*/
	/* Solution CHS: DUT性能差或者射频连接故障。*/
	SP_E_RF_WCN_ANA_POWER_FAILED,
	/* Description ENU: Fetch Bluetooth BDR measurement total result failed.*/
	/* Description CHS: 获取测量结果失败。*/
	/* Solution ENU: Maybe poor DUT performance or instrument error, please check instrument state.*/
	/* Solution CHS: DUT性能差或者仪表问题，请检查仪表状态。*/
	SP_E_RF_WCN_BT_BDR_ANA_TX_PERFORMANCE_FAILED,
	/* Description ENU: Fetch Bluetooth EDR 1M measurement total result failed.*/
	/* Description CHS: 获取蓝牙EDR 1M bits测量结果失败。*/
	/* Solution ENU: Maybe poor DUT performance or instrument error, please check instrument state.*/
	/* Solution CHS: DUT性能差或者仪表问题，请检查仪表状态。*/
	SP_E_RF_WCN_BT_EDR1M_ANA_TX_PERFORMANCE_FAILED,
	/* Description ENU: Fetch Bluetooth EDR 2M measurement total result failed.*/
	/* Description CHS: 获取蓝牙EDR 2M Bits测量结果失败。*/
	/* Solution ENU: Maybe poor DUT performance or instrument error, please check instrument state.*/
	/* Solution CHS: DUT性能差或者仪表问题，请检查仪表状态。*/
	SP_E_RF_WCN_BT_EDR2M_ANA_TX_PERFORMANCE_FAILED,
	/* Description ENU: Fetch Bluetooth measurement total result failed.*/
	/* Description CHS: 获取蓝牙测量结果失败。*/
	/* Solution ENU: Maybe poor DUT performance or instrument error, please check instrument state.*/
	/* Solution CHS: DUT性能差或者仪表问题，请检查仪表状态。*/
	SP_E_RF_WCN_BT_AUTO_ANA_TX_PERFORMANCE_FAILED,
	/* Description ENU: Fetch Bluetooth BLE measurement total result failed.*/
	/* Description CHS: 获取蓝牙BLE测量结果失败。*/
	/* Solution ENU: Maybe poor DUT performance or instrument error, please check instrument state.*/
	/* Solution CHS: DUT性能差或者仪表问题，请检查仪表状态。*/
	SP_E_RF_WCN_BT_BLE_ANA_TX_PERFORMANCE_FAILED,
	/* Description ENU: Turn on/off the vsg failed.*/
	/* Description CHS: 打开或者关闭VSG失败。*/
	/* Solution ENU: Please check the instrument driver version and iqmeasure version or the LAN connection.*/
	/* Solution CHS: 请检查仪表的驱动版本和测量库的版本或者仪表链接状态。*/
	SP_E_RF_WCN_VSG_ENABLE_FAILED,
	/* Description ENU: Load waveform to VSG failed.*/
	/* Description CHS: 加载波形文件失败。*/
	/* Solution ENU: Please check whether the file exist and the file path can't include any Chinese character.*/
	/* Solution CHS: 请检查波形文件是否存在，文件路径不能包含任何中文字符。*/
	SP_E_RF_WCN_VSG_WAVEFORM_FAILED,
	/* Description ENU: Sets up the number of frames for VSG to transmit failed.*/
	/* Description CHS: 配置VSG信号帧数失败。*/
	/* Solution ENU: Please check the input parameter, the valid value must be in range 0~65534.*/
	/* Solution CHS: 请检查输入参数，有效值为0~65534。*/
	SP_E_RF_WCN_VSG_FRAME_SETUP_FAILED,
	/* Description ENU: Sets up VSG failed.*/
	/* Description CHS: 配置VSG失败。*/
	/* Solution ENU: Please check the input parameter channel/signal level/RF port.*/
	/* Solution CHS: 请检查输入参数信道/信号强度/RF端口。*/
	SP_E_RF_WCN_VSG_SETUP_FAILED,
	/* Description ENU: Check if TX is done.*/
	/* Description CHS: 查询VSG是否在IDLE状态。*/
	/* Solution ENU: Please check instrument FW version and the state.*/
	/* Solution CHS: 请检查仪表的FW版本和仪表状态。*/
	SP_E_RF_WCN_VSG_QUERY_STATE_FAILED,
	/* Description ENU: Active/Deactive failed.*/
	/* Description CHS: 打开或关闭GPS测量失败。*/
	/* Solution ENU: Please check the instrument license or driver version.*/
	/* Solution CHS: 请检查仪器的license或者驱动版本。*/
	SP_E_RF_WCN_GPS_ACTIVE,
	/* Description ENU: Configure the input level with type auto range failed.*/
	/* Description CHS: 设置输入信号强度为自动检测失败。*/
	/* Solution ENU: Please check the instrument license or driver version.*/
	/* Solution CHS: 请检查仪器的license或者驱动版本。*/
	SP_E_RF_WCN_AUTO_RANGE,
	/* Description ENU: Perform Analysis on current capture failed.*/
	/* Description CHS: 从抓取数据获取测量结果失败。*/
	/* Solution ENU: Perform data capture failed or DUT bad performance.*/
	/* Solution CHS: 抓取测试数据失败或者DUT性能差。*/
	SP_E_RF_WCN_ANALYZE_MEASUREMENT_FAILED,

	/* Description ENU: WLAN AFC DAC vs FER not linear.*/
	/* Description CHS: WLAN AFC 的 DAC 与 FER 有反转问题。*/
	/* Solution ENU: Please check RF HW or check crystal.*/
	/* Solution CHS: 检查RF硬件或者晶振问题。*/
	SP_E_RF_WCN_AFC_NOLINEAR,

	/* Description ENU: WLAN AFC Best DAC's FER over range.*/
	/* Description CHS: WLAN AFC 的最优 FER 超出范围。*/
	/* Solution ENU: Please check RF HW or check crystal.*/
	/* Solution CHS: 检查RF硬件或者晶振问题。*/
	SP_E_RF_WCN_AFC_OVERRANGE,

	/* Description ENU: WLAN AFC TSX calibration fail.*/
	/* Description CHS: WLAN AFC TSX 校准失败。*/
	/* Solution ENU: Please check RF HW or check crystal.*/
	/* Solution CHS: 检查RF硬件或者晶振问题。*/
	SP_E_RF_WCN_TSX_FAIL,

	/* Description ENU: WLAN APC  calibration fail.*/
	/* Description CHS: WLAN APC  校准失败。*/
	/* Solution ENU: Please check RF HW or check crystal.*/
	/* Solution CHS: 检查RF硬件。*/
	SP_E_RF_WCN_TPC_FAIL,

}E_WCN_ERROR_CODE;
///&&&

///$$$
typedef enum
{
	SP_E_WCDMA_FT_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_WCDMA_FT),

	/* Description ENU: DUT synchronize with instrument fail.*/
	/* Description CHS: 手机与仪表同步失败。*/
	/* Solution ENU:  
	1. Check RF cable connection;
	2. redo AFC calibration;
	3. Check RF HW or SW version.*/
	/* Solution CHS:  
	1. 检查射频线连接；
	2. 重新做AFC校准；
	3. 检查RF硬件或者检查软件版本。*/
	SP_E_WCDMA_FT_SYNC_FAIL,

	/* Description ENU: WCDMA ACLR(adjacent channel leakage rate) fail.*/
	/* Description CHS: WCDMA ACLR（邻道泄漏比）测试失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_WCDMA_FT_ACLR_FAIL,

	/* Description ENU: WCDMA BER(bit error rate) fail.*/
	/* Description CHS: WCDMA BER（误码率）失败。*/
	/* Solution ENU:  Please check test environment or check RF HW.*/
	/* Solution CHS:  请检查测试环境干扰或者射频硬件。*/
	SP_E_WCDMA_FT_BER_FAIL,

	/* Description ENU: WCDMA RSCP(received signal code power) of diversity fail.*/
	/* Description CHS: WCDMA 分集RSCP（接收信号码功率）失败。*/
	/* Solution ENU:  Please redo WCDMA AGC calibration or check RF HW..*/
	/* Solution CHS:  重新做WCDMA AGC校准或者检查射频硬件。*/
	SP_E_WCDMA_FT_DIVRSCP_FAIL,

	/* Description ENU: WCDMA BER(bit error rate) of diversity fail.*/
	/* Description CHS: WCDMA分集BER（误码率）失败。*/
	/* Solution ENU:  Please check test environment or check RF HW.*/
	/* Solution CHS:  请检查测试环境是否存在干扰或者检查射频硬件。*/
	SP_E_WCDMA_FT_DIVBER_FAIL,

	/* Description ENU: WCDMA EVM(error vector magnitude) fail.*/
	/* Description CHS: WCDMA EVM（误差矢量幅度）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_WCDMA_FT_EVM_FAIL,

	/* Description ENU: WCDMA FER(frequency error rate) fail.*/
	/* Description CHS: WCDMA FER（频率误差）失败。*/
	/* Solution ENU:  Please check test environment or check RF HW.*/
	/* Solution CHS:   请检查测试环境或者射频硬件。*/
	SP_E_WCDMA_FT_FER_FAIL,

	/* Description ENU: WCDMA ILPC(inner loop power control) fail.*/
	/* Description CHS: WCDMA ILPC(内环功控)失败。*/
	/* Solution ENU:  Please redo WCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做WCDMA APC校准或者检查射频硬件。*/
	SP_E_WCDMA_FT_ILPC_FAIL,

	/* Description ENU: WCDMA MAXP(maximum power) fail.*/
	/* Description CHS: WCDMA MAXP(最大功率)失败。*/
	/* Solution ENU:  Please redo WCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做WCDMA APC校准或者检查射频硬件。*/
	SP_E_WCDMA_FT_MAXP_FAIL,

	/* Description ENU: WCDMA MINP(minimum power) fail.*/
	/* Description CHS: WCDMA MINP(最小功率)失败。*/
	/* Solution ENU:  Please redo WCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做WCDMA APC校准或者检查射频硬件。*/
	SP_E_WCDMA_FT_MINP_FAIL,

	/* Description ENU: WCDMA OBW(occupied bandwidth) fail.*/
	/* Description CHS: WCDMA OBW（占用带宽）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_WCDMA_FT_OBW_FAIL,

	/* Description ENU: WCDMA PCDE(peak code domain error) fail.*/
	/* Description CHS: WCDMA PCDE（峰值码域误差）失败。*/
	/* Solution ENU:  Please check RF HW or check actual max power.*/
	/* Solution CHS:  请检查射频硬件或者检查最大功率是否正常。*/
	SP_E_WCDMA_FT_PCDE_FAIL,

	/* Description ENU: WCDMA DUT power fail.*/
	/* Description CHS: WCDMA 手机发射功率失败。*/
	/* Solution ENU:  Please check whether the SW version to support control UE power by tool.*/
	/* Solution CHS:  请检查软件版本是否支持工具控制UE功率。*/
	SP_E_WCDMA_FT_POWER_FAIL,

	/* Description ENU: WCDMA RSCP(received signal code power) fail.*/
	/* Description CHS: WCDMA RSCP（接收信号码功率）失败。*/
	/* Solution ENU:  Please redo WCDMA AGC calibration or check RF HW or check cable loss.*/
	/* Solution CHS:  重新做WCDMA AGC校准或者检查射频硬件或者检查线损。*/
	SP_E_WCDMA_FT_RSCP_FAIL,

	/* Description ENU: WCDMA SEM(spectrum emission mask) fail.*/
	/* Description CHS: WCDMA SEM（频谱杂散模板）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_WCDMA_FT_SEM_FAIL,
}SPAT_WCDMA_FT_ERROR;
///&&&

///$$$
typedef enum
{
	SP_E_TD_FT_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_TD_FT),

	/* Description ENU: DUT synchronize with instrument fail.*/
	/* Description CHS: 手机与仪表同步失败。*/
	/* Solution ENU:  
	1. Check RF cable connection;
	2. redo AFC calibration;
	3. Check RF HW or SW version.*/
	/* Solution CHS:  
	1. 检查射频线连接；
	2. 重新做AFC校准；
	3. 检查RF硬件或者检查软件版本。*/
	SP_E_TD_FT_SYNC_FAIL,

	/* Description ENU: TDSCDMA ACLR(adjacent channel leakage rate) fail.*/
	/* Description CHS: TDSCDMA ACLR（邻道泄漏比）测试失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_ACLR_FAIL,

	/* Description ENU: TDSCDMA BER(bit error rate) fail.*/
	/* Description CHS: TDSCDMA BER（误码率）失败。*/
	/* Solution ENU:  Please check test environment or check RF HW.*/
	/* Solution CHS:  请检查测试环境干扰或者射频硬件。*/
	SP_E_TD_FT_BER_FAIL,

	/* Description ENU: TDSCDMA EVM(error vector magnitude) fail.*/
	/* Description CHS: TDSCDMA EVM（误差矢量幅度）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_EVM_FAIL,

	/* Description ENU: TDSCDMA FER(frequency error rate) fail.*/
	/* Description CHS: TDSCDMA FER（频率误差）失败。*/
	/* Solution ENU:  Please check test environment or check RF HW.*/
	/* Solution CHS:   请检查测试环境或者射频硬件。*/
	SP_E_TD_FT_FER_FAIL,

	/* Description ENU: TDSCDMA ILPC(inner loop power control) fail.*/
	/* Description CHS: TDSCDMA ILPC(内环功控)失败。*/
	/* Solution ENU:  Please redo TDSCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做TDSCDMA APC校准或者检查射频硬件。*/
	SP_E_TD_FT_ILPC_FAIL,

	/* Description ENU: TDSCDMA MAXP(maximum power) fail.*/
	/* Description CHS: TDSCDMA MAXP(最大功率)失败。*/
	/* Solution ENU:  Please redo TDSCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做TDSCDMA APC校准或者检查射频硬件。*/
	SP_E_TD_FT_MAXP_FAIL,

	/* Description ENU: TDSCDMA MINP(minimum power) fail.*/
	/* Description CHS: TDSCDMA MINP(最小功率)失败。*/
	/* Solution ENU:  Please redo TDSCDMA APC calibration or check RF HW..*/
	/* Solution CHS:  重新做TDSCDMA APC校准或者检查射频硬件。*/
	SP_E_TD_FT_MINP_FAIL,

	/* Description ENU: TDSCDMA OBW(occupied bandwidth) fail.*/
	/* Description CHS: TDSCDMA OBW（占用带宽）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_OBW_FAIL,

	/* Description ENU: TDSCDMA PCDE(peak code domain error) fail.*/
	/* Description CHS: TDSCDMA PCDE（峰值码域误差）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_PCDE_FAIL,

	/* Description ENU: TDSCDMA RSCP(received signal code power) fail.*/
	/* Description CHS: TDSCDMA RSCP（接收信号码功率）失败。*/
	/* Solution ENU:  Please redo TDSCDMA AGC calibration or check RF HW or check cable loss.*/
	/* Solution CHS:  重新做TDSCDMA AGC校准或者检查射频硬件或者检查线损。*/
	SP_E_TD_FT_RSCP_FAIL,

	/* Description ENU: TDSCDMA PVT(power vs. time) fail.*/
	/* Description CHS: TDSCDMA PVT（功率时间模板）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_PVT_FAIL,

	/* Description ENU: TDSCDMA SEM(spectrum emission mask) fail.*/
	/* Description CHS: TDSCDMA SEM（频谱杂散模板）失败。*/
	/* Solution ENU:  Please check RF HW or check actual UE power.*/
	/* Solution CHS:  请检查射频硬件或者检查真实UE功率是否正常。*/
	SP_E_TD_FT_SEM_FAIL,
}SPAT_TD_FT_ERROR;
///&&&

///$$$
typedef enum
{
	SP_E_TD_CAL_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_TD_CAL),

	/* Description ENU: TDSCDMA Calibration parameter invalid.*/
	/* Description CHS: TDSCDMA校准参数无效。*/
	/* Solution ENU:  Please check RF HW or check actual max power.*/
	/* Solution CHS:  请检查射频硬件或者检查最大功率是否正常。*/
	SP_E_TD_CAL_INVALID_PARAMETER,
	/* Description ENU: Instrument return invalid power data.*/
	/* Description CHS: TDSCDMA校准仪表返回的功率无效。*/
	/* Solution ENU:  Check the power linearity of the DUT.*/
	/* Solution CHS:  检查Transceiver的线性度。*/
	SP_E_TD_CAL_POWER_INVALID,
	/* Description ENU: Failure to search for TDSCDMA Scan target power in burst mode.*/
	/* Description CHS: TDSCDMA功率扫描搜索目标功率失败。*/
	/* Solution ENU: Check saturation power of the DUT.*/
	/* Solution CHS: 检查手机的饱和功率。*/
	SP_E_TD_CAL_APC_SCAN,
	/* Description ENU: Get the maximum number of TDSCDMA calibration points supported by the instrument is exception.*/
	/* Description CHS: TDSCDMA 获取仪器支持的最大校准点数出错。*/
	/* Solution ENU: Please contact the tool engineer.*/
	/* Solution CHS: 请联系工具工程师。*/
	SP_E_TD_CAL_LOAD_INS_SETTING,
	/* Description ENU: Failure to search for TDSCDMA max power in burst mode.*/
	/* Description CHS: TDSCDMA 校准下搜索最大功率失败。*/
	/* Solution ENU: Redo power scan or the power linearity of the DUT.*/
	/* Solution CHS: 重新功率扫描或者检查DUT的功率线性度。*/
	SP_E_TD_CAL_NOT_FIND_MAXPOWER,
	/* Description ENU: Failure to search for TDSCDMA  target power in burst mode.*/
	/* Description CHS: TDSCDMA校准搜索目标功率失败。*/
	/* Solution ENU: Redo power scan or check saturation power of the DUT.*/
	/* Solution CHS: 重新功率扫描或者检查DUT的饱和功率。*/
	SP_E_TD_CAL_NOT_FIND_POWER,
	/* Description ENU: TDSCDMA calibration calculated TX gain word out of range. */
	/* Description CHS: TDSCDMA校准计算出来的TX控制字超出限值。*/
	/* Solution ENU: Please contact the RF engineer.*/
	/* Solution CHS: 请联系RF工程师。*/
	SP_E_TD_CAL_TXGAIN_OVER_RANGE,
	/* Description ENU: After the TDSCDMA APC calibration gain index is abnormal, the high power gain index should be less than the small power gain index.*/
	/* Description CHS: TDSCDMA APC校准后的gain index异常，大功率的gain index应该小于小功率的gain index。*/
	/* Solution ENU: Please contact the RF engineer.*/
	/* Solution CHS: 请联系RF工程师。*/
	SP_E_TD_CAL_APC_CHECK,
	/* Description ENU: TDSCDMA RX RSSI out of range.*/
	/* Description CHS: TDSCDMA RX RSSI 超出限值。*/
	/* Solution ENU: Please contact the RF engineer.*/
	/* Solution CHS: 请联系RF工程师。*/
	SP_E_TD_CAL_RSSI_OVER_RANGE,
}SPAT_TD_CAL_ERROR;
///&&&

///$$$
typedef enum{
    SP_E_CHECK_WRITE_X_BASE_ERROR			 = MODULE_BASE_ERROR(MODULE_CHECK_WIRTE_X),

    /* Description ENU: NBD Check Efuse Fail.*/
    /* Description CHS: NBD 检测Efuse写入失败。*/
    /* Solution ENU:  please check whether the DUT has done NBD Authorize Test*/
    /* Solution CHS:  请检查该测试手机已经完成NBD写Efuse工站*/
    SP_E_CHECKX_NBD_CHECK_EFUSE_FAIL,

    /* Description ENU: Check max SN Length Fail.*/
    /* Description CHS: PhaseCheck SN长度超出限制。 SP09 SN 24位，SP15 64位。*/
    /* Solution ENU:  Please Check Input*/
    /* Solution CHS:  检测SN输入长度*/
    SP_E_CHECK_WRITEX_CHECK_SN_LENGTH_FAIL,

}SPAT_CHECK_WRITE_X_ERR;
///&&&

///$$$
typedef enum {
    SP_E_SECURITY_BASE_ERROR                        = MODULE_BASE_ERROR(MODULE_SECURITY),

    /* Description ENU: check secure boot failed.*/
    /* Description CHS: secure boot 标志位检查失败。*/
    /* Solution ENU:  please check the secure boot flag.*/
    /* Solution CHS:  请检查secure boot标志位。*/
    SP_E_SECURITY_SECURE_BOOT_FAILED,

    /* Description ENU: IFFA has not been written.*/
    /* Description CHS: IFFA 未写入。*/
    /* Solution ENU:  please retry write IFFA to DUT.*/
    /* Solution CHS:  请重新写入IFFA。*/
    SP_E_SECURITY_IFFA_HAS_NOT_WRITTEN,

    /* Description ENU: IFFA key is not matched.*/
    /* Description CHS: IFFA key 不匹配。*/
    /* Solution ENU:  please check IFFA key in DUT and sequence file.*/
    /* Solution CHS:  请检查DUT和sequence文件里的IFFA key是否一致。*/
    SP_E_SECURITY_IFFA_KEY_NOT_MATCH,

    /* Description ENU: SOTER has not been written.*/
    /* Description CHS: SOTER 未写入。*/
    /* Solution ENU:  please retry write SOTER to DUT.*/
    /* Solution CHS:  请重新写入Soter。*/
    SP_E_SECURITY_SOTER_HAS_NOT_WRITTEN,

    /* Description ENU: SOTER key is not matched.*/
    /* Description CHS: SOTER key 不匹配。*/
    /* Solution ENU:  please check SOTER key in DUT and sequence file.*/
    /* Solution CHS:  请检查DUT和sequence文件里的SOTER key是否一致。*/
    SP_E_SECURITY_SOTER_KEY_NOT_MATCH,

    /* Description ENU: SIMLOCK Write failed.*/
    /* Description CHS: SIMLOCK 写失败。*/
    /* Solution ENU:  please check whether the DUT write SIMLOCK Failed*/
    /* Solution CHS:  请检查该测试手机写SIMLOCK状态*/
    SP_E_SECURITY_SIMLOCK_CHECK_WRITE_FAILED,

    /* Description ENU: SIMLOCK has no written.*/
    /* Description CHS: SIMLOCK 没有写入。*/
    /* Solution ENU:  please check whether SIMLOCK has been written to the DUT*/
    /* Solution CHS:  请检查该测试手机是否已经写入SIMLOCK*/
    SP_E_SECURITY_SIMLOCK_CHECK_HAS_NO_WRITE,

    /* Description ENU: Network locks verify failed.*/
    /* Description CHS: 网络锁检查失败。*/
    /* Solution ENU:  please check the DUT whitelist*/
    /* Solution CHS:  请检查该测试手机白名单数据*/
    SP_E_SECURITY_SIMLOCK_CHECK_NETWORK_LOCK_FAILED,

    /* Description ENU: Network subset locks verify failed.*/
    /* Description CHS: 网络子锁检查失败。*/
    /* Solution ENU:  please check the DUT whitelist*/
    /* Solution CHS:  请检查该测试手机白名单数据*/
    SP_E_SECURITY_SIMLOCK_CHECK_NETWORK_LOCK_SUBSET_FAILED,

    /* Description ENU: Server Provider locks verify failed.*/
    /* Description CHS: 服务供应商锁检查失败。*/
    /* Solution ENU:  please check the DUT whitelist*/
    /* Solution CHS:  请检查该测试手机白名单数据*/
    SP_E_SECURITY_SIMLOCK_CHECK_SP_FAILED,

	/* Description ENU: Failed to connect rsa engine.*/
	/* Description CHS: 连接RSA引擎失败*/
	/* Solution ENU:  please check the information of softdog or rsa key file*/
	/* Solution CHS:  请检查加密狗或RSA密钥对文件信息*/
	SP_E_SECURITY_SIMLOCK_CONNECT_RSA_ENGINE,

	/* Description ENU: Invalid simlock image file.*/
	/* Description CHS: 无效的锁网文件*/
	/* Solution ENU:  please check simlock file*/
	/* Solution CHS:  请检查锁网文件*/
	SP_E_SECURITY_SIMLOCK_INVALID_SIMLOCK_FILE,

	/* Description ENU: Failed to load simlock image file.*/
	/* Description CHS: 加载锁网文件失败*/
	/* Solution ENU:  please check simlock image file*/
	/* Solution CHS:  请检查锁网文件*/
	SP_E_SECURITY_SIMLOCK_LOAD_SIMLOCK_FILE_FAILED,

    /* Description ENU: Failed to load reliance image file.*/
    /* Description CHS: 加载Reliance文件失败*/
    /* Solution ENU:  please check reliance file*/
    /* Solution CHS:  请检查Reliance文件*/
    SP_E_SECURITY_SIMLOCK_LOAD_RELIANCE_FILE_FAILED,

	/* Description ENU: Invalid IMEI.*/
	/* Description CHS: 无效的IMEI*/
	/* Solution ENU:  please check phone IMEI*/
	/* Solution CHS:  请检查设备IMEI*/
	SP_E_SECURITY_SIMLOCK_INVALID_IMEI,

	/* Description ENU: RSA private key decryption failed.*/
	/* Description CHS: 私钥解密失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_SIMLOCK_PRIKEY_DECRYPTION_FAILED,

	/* Description ENU: Failed to write HUK.*/
	/* Description CHS: 写HUK失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_SEND_HUK_FAILED,

	/* Description ENU: Failed to get public key.*/
	/* Description CHS: 获取公钥失败*/
	/* Solution ENU:  lease check if there is a rsa key*/
	/* Solution CHS:  请检查是否存在密钥对信息*/
	SP_E_SECURITY_SIMLOCK_GET_PUBLIC_KEY_FAILED,

	/* Description ENU: Failed to write public key.*/
	/* Description CHS: 写公钥失败*/
	/* Solution ENU:  Please check whether the public key matches*/
	/* Solution CHS:  请检查公钥是否匹配*/
	SP_E_SECURITY_SIMLOCK_WRITE_PUBLIC_KEY_FAILED,

	/* Description ENU: Failed to get auth data.*/
	/* Description CHS: 没有获取鉴权数据*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_NULL_AUTHENTICATE_DATA,

	/* Description ENU: Failed to identify process.*/
	/* Description CHS: 处理鉴权数据失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_SIMLOCK_IDENTIFY_PROCESS_FAILED,
	
	/* Description ENU: Failed to authenticate.*/
	/* Description CHS: 鉴权失败*/
	/* Solution ENU:  Please check whether the key pair matches*/
	/* Solution CHS:  请检查密钥对是否匹配*/
	SP_E_SECURITY_SIMLOCK_AUTHENTICATE_FAILED,

	/* Description ENU: Failed to get pin puk.*/
	/* Description CHS: 获取解锁码数据失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_SIMLOCK_GET_PIN_PUK_FAILED,

	/* Description ENU: Failed to write pinpuk.*/
	/* Description CHS: 写pinpuk失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_WRITE_PINPUK_FAILED,

	/* Description ENU: Failed to write simlock data.*/
	/* Description CHS: 写锁网数据失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_WRITE_SIMLOCKDATA_FAILED,

	/* Description ENU: Failed to encode imei by private key .*/
	/* Description CHS: 私钥加密IMEI失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_SIMLOCK_PRI_ENCODE_IMEI_FAILED,

	/* Description ENU: Failed to binging imei.*/
	/* Description CHS: 绑定IMEI失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_BINDING_IMEI_FAILED,

	/* Description ENU: Failed to get hash data.*/
	/* Description CHS: 获取哈希数据失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_READ_HASH_DATA_FAILED,

	/* Description ENU: Failed to encode hash by private key .*/
	/* Description CHS: 私钥加密哈希失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_SIMLOCK_PRI_ENCODE_HASH_FAILED,

	/* Description ENU: Failed to write hash data.*/
	/* Description CHS: 写哈希数据失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_SIMLOCK_WRITE_HASH_DATA_FAILED,

    /* Description ENU: Failed to retrieve reliance data.*/
    /* Description CHS: 获取Reliance数据失败*/
    /* Solution ENU:  please check the reliance file path*/
    /* Solution CHS:  请检查reliance文件路径*/
    SP_E_SECURITY_SIMLOCK_GET_RELIANCE_FAILED,

    /* Description ENU: Failed to send reliance to UE.*/
    /* Description CHS: 写Reliance数据失败*/
    /* Solution ENU:  please check the reliance data*/
    /* Solution CHS:  请检查reliance数据内容和长度*/
    SP_E_SECURITY_SIMLOCK_SEND_RELIANCE_FAILED,
	
	/* Description ENU: Invoke Simlock key callback function fail.*/
	/* Description CHS: SimLock Key回调函数执行返回失败*/
	/* Solution ENU:  Contact with developer*/
	/* Solution CHS:  请联络程序开发 */
	SP_E_SECURITY_SIMLOCK_KEY_CALLBACK_INVOKE_FAILED,

	/* Description ENU: Failed to connect simlock server.*/
	/* Description CHS: 连接SIMLock服务器失败*/
	/* Solution ENU:  Please check whether the server is opened and the server ip and port information of the configuration*/
	/* Solution CHS:  请检查是否开启服务器及检查配置的服务器地址,端口号信息*/
	SP_E_SECURITY_SIMLOCK_NOT_CONNECT_SERVER,

	/* Description ENU: Simlock file version information is incorrect.*/
	/* Description CHS: 锁网文件版本信息不正确*/
	/* Solution ENU:  please check simlock file version information*/
	/* Solution CHS:  请检查锁网文件的版本配置信息*/
	SP_E_SECURITY_SIMLOCK_INCORRECT_SIMLOCK_VERSION_INFO,

	/* Description ENU: Max locks information is incorrect in simlock xml file.*/
	/* Description CHS: Simlock xml文件中max_locks配置信息不正确*/
	/* Solution ENU:  please check max locks information in simlock xml file*/
	/* Solution CHS:  请检查锁网文件的最大锁数量配置信息*/
	SP_E_SECURITY_SIMLOCK_INCORRECT_SIMLOCK_MAXLOCKS_INFO,
	/* Description ENU: Failed to connect rsa engine.*/
	/* Description CHS: 连接RSA引擎失败*/
	/* Solution ENU:  please check the information of softdog or rsa key file*/
	/* Solution CHS:  请检查加密狗或RSA密钥对文件信息*/
	SP_E_SECURITY_COMM_CONNECT_RSA_ENGINE,

	/* Description ENU: Failed to connect simlock server.*/
	/* Description CHS: 连接SIMLock服务器失败*/
	/* Solution ENU:  Please check whether the server is opened and the server ip and port information of the configuration*/
	/* Solution CHS:  请检查是否开启服务器及检查配置的服务器地址,端口号信息*/
	SP_E_SECURITY_COMM_NOT_CONNECT_SERVER,

	/* Description ENU: Failed to write HUK.*/
	/* Description CHS: 写HUK失败*/
	/* Solution ENU:  please check the modem software version*/
	/* Solution CHS:  请检查软件版本是否支持锁网功能*/
	SP_E_SECURITY_COMM_SEND_HUK_FAILED,

	/* Description ENU: Failed to write public key.*/
	/* Description CHS: 写公钥失败*/
	/* Solution ENU:  Please check whether the public key matches*/
	/* Solution CHS:  请检查公钥是否匹配*/
	SP_E_SECURITY_COMM_WRITE_PUBLIC_KEY_FAILED,

	/* Description ENU: Failed to authenticate.*/
	/* Description CHS: 鉴权失败*/
	/* Solution ENU:  Please check whether the key pair matches*/
	/* Solution CHS:  请检查密钥对是否匹配*/
	SP_E_SECURITY_COMM_AUTHENTICATE_FAILED,

	/* Description ENU: Failed to get hash.*/
	/* Description CHS: 从手机获取Hash失败*/
	/* Solution ENU:  Please check whether the phone is ready/
	/* Solution CHS:  请检查密钥对是否匹配*/
	SP_E_SECURITY_COMM_GET_HASH_FAILED,

	/* Description ENU: Failed to send encrypted hash to phone.*/
	/* Description CHS: 向手机发送私钥加密的Hash失败*/
	/* Solution ENU:  Please check whether the phone is ready*/
	/* Solution CHS:  请检查密钥对是否匹配*/
	SP_E_SECURITY_COMM_SEND_ENCRYPTED_HASH_FAILED,

	/* Description ENU: Failed to encode hash by private key .*/
	/* Description CHS: 私钥加密哈希失败*/
	/* Solution ENU:  please check rsa key*/
	/* Solution CHS:  请检查是否正确配置密钥对信息*/
	SP_E_SECURITY_COMM_PRI_ENCODE_HASH_FAILED

} SPAT_SECURITY_ERR;
///&&&

///$$$
typedef enum {
    SP_E_DEPLOY_BASE_ERROR                        = MODULE_BASE_ERROR(MODULE_DEPLOY),

    /* Description ENU: system init failed.*/
    /* Description CHS: 系统初始化失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SYSTEMINIT_FAILED,

    /* Description ENU: get deviceID failed.*/
    /* Description CHS: 获取deviceID失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_GET_DEVICEID_FAILED,

    /* Description ENU: check secure boot failed.*/
    /* Description CHS: Set RTC失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SETRTC_FAILED,

    /* Description ENU: set ROTPK failed.*/
    /* Description CHS: 设置ROTPK失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SET_ROTPK_FAILED,

    /* Description ENU: get ROTPK failed.*/
    /* Description CHS: 获取ROTPK失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_GET_ROTPK_FAILED,

    /* Description ENU: set IFFA key failed.*/
    /* Description CHS: 设置IFFA key失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SET_IFFA_KEY_FAILED,

    /* Description ENU: set AndroidAttestation Keybox failed.*/
    /* Description CHS: 设置AndroidAttestation Keybox失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SET_ANDROIDATTESTATION_KEYBOX_FAILED,

    /* Description ENU: Attestation keybox has already been deployed.*/
    /* Description CHS: 当前手机中已部署过Attestation keybox，无法再次部署。*/
    /* Solution ENU: please check hardware.*/
    /* Solution CHS: 请检查手机硬件。*/
    SP_E_SECURITY_ATTESTATION_KEYBOX_ALREADY_SET,

    /* Description ENU: Attestation keybox is mismatching the format of this project.*/
    /* Description CHS: 输入的Attestation keybox和当前项目预设格式不匹配。*/
    /* Solution ENU: please check the relationship between hardware and keybox.*/
    /* Solution CHS: 请检查手机硬件版本与keybox的关系。*/
    SP_E_SECURITY_ATTESTATION_KEYBOX_MATCH_FAILED,

    /* Description ENU: check Attestation Keybox failed, keybox has not been written.*/
    /* Description CHS: 检查Attestation Keybox失败。*/
    /* Solution ENU: please check the UE whether to write Attestation Keybox.*/
    /* Solution CHS: 请检查手机软件是否写入Attestation Keybox。*/
    SP_E_SECURITY_DEPLOY_CHECK_ATEST_KEYBOX_FAILED,

    /* Description ENU: check Windvine Keybox failed, windvine keybox has not been written.*/
    /* Description CHS: check Windvine Keybox失败，未写入windvine keybox。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SET_WINDVINE_KEYBOX_FAILED,

    /* Description ENU: Windvine keybox has already been deployed.*/
    /* Description CHS: 当前手机中已部署过Windvine keybox，无法再次部署。*/
    /* Solution ENU: please check hardware.*/
    /* Solution CHS: 请检查手机硬件。*/
    SP_E_SECURITY_WINDVINE_KEYBOX_ALREADY_SET,

    /* Description ENU: Windvine keybox is mismatching the format of this project.*/
    /* Description CHS: 输入的Windvine keybox和当前项目预设格式不匹配。*/
    /* Solution ENU: please check the relationship between hardware and keybox.*/
    /* Solution CHS: 请检查手机硬件版本与keybox的关系。*/
    SP_E_SECURITY_WINDVINE_KEYBOX_MATCH_FAILED,

    /* Description ENU: check Windvine Keybox failed.*/
    /* Description CHS: 检查Windvine Keybox失败。*/
    /* Solution ENU: please check the UE whether to write Windvine Keybox.*/
    /* Solution CHS: 请检查手机软件是否写入Windvine Keybox。*/
    SP_E_SECURITY_DEPLOY_CHECK_WINDVINE_KEYBOX_FAILED,

    /* Description ENU: set FIDO failed.*/
    /* Description CHS: 设置FIDO失败。*/
    /* Solution ENU: please check the UE version.*/
    /* Solution CHS: 请检查手机软件版本是否支持写入FIDO。*/
    SP_E_SECURITY_DEPLOY_SET_FIDO_FAILED,

    /* Description ENU: check FIDO failed.*/
    /* Description CHS: 检查FIDO失败。*/
    /* Solution ENU: please check the UE version.*/
    /* Solution CHS: 请检查手机软件版本是否写入FIDO。*/
    SP_E_SECURITY_DEPLOY_CHECK_FIDO_FAILED,

    /* Description ENU: send system close DIAG cmd failed.*/
    /* Description CHS: 发送System close命令失败。*/
    /* Solution ENU: please check the UE whether to support security deploy.*/
    /* Solution CHS: 请检查手机软件是否支持安全部署。*/
    SP_E_SECURITY_DEPLOY_SYSTEM_CLOSE_FAILED,

	/* Description ENU: Not find attestation keybox file.*/
	/* Description CHS: 不存在attestation keybox文件。*/
	/* Solution ENU: please check the attestation keybox file.*/
	/* Solution CHS: 请检查attestation keybox文件。*/
	SP_E_SECURITY_DEPLOY_NOT_FIND_AT_KEYBOX_FILE,

	/* Description ENU: Not find windvine keybox file.*/
	/* Description CHS: 不存在windvine keybox文件。*/
	/* Solution ENU: please check the windvine keybox file.*/
	/* Solution CHS: 请检查windvine keybox文件。*/
	SP_E_SECURITY_DEPLOY_NOT_FINE_WV_KEYBOX_FILE,
	
	/* Description ENU: Not find ifaa key file.*/
	/* Description CHS: 没有ifaa key文件。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_NOT_FIND_IFAA_KEYFILE,

	/* Description ENU: Fail to load ifaa key file.*/
	/* Description CHS: 加载ifaa key文件失败。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_LOAD_IFAA_KEYFILE,

	/* Description ENU: Fail to write soter info to database.*/
	/* Description CHS: 写soter信息至数据库失败。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_WRITE_SOTER_DATBASE,

	/* Description ENU: Invalid soter data.*/
	/* Description CHS: 无效的soter数据。*/
	/* Solution ENU: please check the software version.*/
	/* Solution CHS: 请检查软件版本。*/
	SP_E_SECURITY_DEPLOY_INVALID_SOTER_DATA,

	/* Description ENU: Not find fdio file.*/
	/* Description CHS: 不存在fdio文件。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_NOT_FIND_FDIO_FILE,

	/* Description ENU: Fail to load fdio file.*/
	/* Description CHS: 加载fdio文件失败。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_LOAD_FDIO_FILE,

	/* Description ENU: Fail to connect security server.*/
	/* Description CHS: 连接安全部署服务器失败。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_CONNECT_SERVER,

	/* Description ENU: Security server do not respond.*/
	/* Description CHS: 安全部署服务器没有响应。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_SERVER_NOT_RESPOND,

	/* Description ENU: Invalid security server data.*/
	/* Description CHS: 无效的安全部署服务器数据。*/
	/* Solution ENU: please check the security server.*/
	/* Solution CHS: 请检查部署服务器。*/
	SP_E_SECURITY_DEPLOY_INVALID_SERVER_COMMAND,

	/* Description ENU: Invalid attestation keybox format.*/
	/* Description CHS: 无效格式的attestation Keybox。*/
	/* Solution ENU: please check the attestation keybox file.*/
	/* Solution CHS: 请检查attestation keybox文件。*/
	SP_E_SECURITY_DEPLOY_INVALID_ATTESTATION_KEYBOX,

	/* Description ENU: Invalid windvine keybox format.*/
	/* Description CHS: 无效格式的windvine Keybox。*/
	/* Solution ENU: please check the windvine keybox file.*/
	/* Solution CHS: 请检查windvine keybox文件。*/
	SP_E_SECURITY_DEPLOY_INVALID_WINDVINE_KEYBOX,

	/* Description ENU: Fail to delete attestation keybox from db file.*/
	/* Description CHS: 删除attestation keybox内容失败。*/
	/* Solution ENU: please check the attestation keyboxfile.*/
	/* Solution CHS: 请检查attestation keybox文件。*/
	SP_E_SECURITY_DEPLOY_DELETE_ATTESTATION_KEYBOX,

	/* Description ENU: Fail to delete windvine keybox from db file.*/
	/* Description CHS: 删除windvine keybox内容失败。*/
	/* Solution ENU: please check the windvine keybox file.*/
	/* Solution CHS: 请检查windvine keybox文件。*/
	SP_E_SECURITY_DEPLOY_DELETE_WINDVINE_KEYBOX,

	/* Description ENU: Fail to get attestation keybox from db file.*/
	/* Description CHS: 获取attestation keybox内容失败。*/
	/* Solution ENU: please check the attestation keybox file.*/
	/* Solution CHS: 请检查attestation keybox db文件。*/
	SP_E_SECURITY_DEPLOY_GET_ATTESTATION_KEYBOX_FAIL


} SPAT_SIMLOCK_ERR;
///&&&


///$$$
typedef enum {
	SP_E_TEST_NV_BASE                         = MODULE_BASE_ERROR(MODULE_NV_TEST),
    /* Description ENU: NV do not equal Share Memory*/
    /* Description CHS: NV和共享内存的内容不一致*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_SHARE_NOT_EQUAL,

    /* Description ENU: NV do not equal Fix Value*/
    /* Description CHS: NV和指定值的内容不一致*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_FIX_NOT_EQUAL,

    /* Description ENU: NV Flag do not equal Fix Flag*/
    /* Description CHS: NV标志位和指定的标志位不一致*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_FLAG_NOT_EQUAL,

    /* Description ENU: Throw exception when compare with Share Memory*/
    /* Description CHS: 在检查和共享内存是否一致时，抛出了异常*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_SHARE_EXCEPTION,

    /* Description ENU: Throw exception when compare with Fix Value*/
    /* Description CHS: 在检查和指定值是否一致时，抛出了异常*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_FIX_EXCEPTION,

    /* Description ENU: input parameter is invalid*/
    /* Description CHS: 输入的参数非法*/
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_TEST_NV_INVALID_PARAM
}SPAT_TEST_ERR;
///&&&


///$$$
typedef enum {
    SP_E_CUSTOMIZE_BASE_ERROR                        = MODULE_BASE_ERROR(MODULE_CUSTOMIZE),

    /* Description ENU: check precamera type failed.*/
    /* Description CHS: 检查主摄像头类型失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_MAINCAMERA_TYPE_ERROR,

    /* Description ENU: check precamera type size failed.*/
    /* Description CHS: 检查主摄像头Size失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_MAINCAMERA_SIZE_ERROR,

    /* Description ENU: check precamera type failed.*/
    /* Description CHS: 检查前置摄像头类型失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_PRECAMERA_TYPE_ERROR,

    /* Description ENU: check precamera size failed.*/
    /* Description CHS: 检查前置摄像头Size失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_PRECAMERA_SIZE_ERROR,

    /* Description ENU: check Tp type failed.*/
    /* Description CHS: 检查TP类型失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_TP_TYPE_ERROR,

    /* Description ENU: check LCD type failed.*/
    /* Description CHS: 检查LCD类型失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_LCD_TYPE_ERROR,

    /* Description ENU: check CPLC type failed.*/
    /* Description CHS: 检查CPLC类型失败。*/
    /* Solution ENU: please check the UE whether to support AT command.*/
    /* Solution CHS: 请查看软件版本是否支持该命令。*/
    SP_E_CHECK_CPLC_TYPE_ERROR,

    /* Description ENU: Control JIG fail.*/
    /* Description CHS: 控制JIG错误 */
    /* Solution ENU: Please check the JIG port setting and connection.*/
    /* Solution CHS: 请检查JIG串口设置和连接。*/
    SP_E_JIG_ERROR,

    /* Description ENU: Usage count is 0.*/
    /* Description CHS: 计数为0 */
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_NO_USAGE_COUNT,

    /* Description ENU: Unknown BarCode.*/
    /* Description CHS: 无法识别的条码。 */
    /* Solution ENU: */
    /* Solution CHS: */
    SP_E_UNKNOWN_BARCODE,

	/* Description ENU: MES fail*/
	/* Description CHS: MES fail */
	/* Solution ENU: */
	/* Solution CHS: */
	SP_E_MES_ERROR,

} SPAT_CUSTOMIZE_ERR;
///&&&

#endif /* AFX_GLOBAL_ERR_H__DE321B2F_78A9_42A3_8420_A9680F528D01__INCLUDED_ */