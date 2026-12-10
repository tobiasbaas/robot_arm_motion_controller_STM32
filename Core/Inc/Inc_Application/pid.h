/***************************************************************************
 *  PID-Class
 *************************************************************************** 
 * 
 *  Copyright 2025 Tobias Baas
 *  tobias.baas@h-ka.de
 *
 *  VER: 00.01.00 // Erste Version Jan. 2025
*****************************************************************************/

#ifndef _PID_H
#define _PID_H

#include "parameter.h"
#include "axis.h"

// forward declaration
class axis_class;

class PID_class
{
	private:
		axis_class* 		myAxis;
		parameter_class* 	myParameter;
		error_class* 		myError;

		float PIDrunIntern(float position, float slowed_target, float p, float i, float d, float y_max);

	public:
		PID_class(/* args */);
		bool setParameter(CMD_STRUCT* cmd);
		bool refresh_parameter(void);
		void init(axis_class* Axis_ptr,parameter_class*  myParameter_ptr,error_class* myError_ptr);
		float PIDrun(float position, float slowed_target);		// open-loop parameter set
		float PIDrunFOC(float position, float slowed_target);	// FOC parameter set
		bool servo_on_off(bool);
		void reset(void);

		bool servo_on; // flag for servo state

		#define MAX_NUM_PARAMETER_PID 9
		// parameter TYPES: _UINT64, _UINT32, _UINT16, _INT64, _INT32, _INT16, _FLOAT, _DOUBLE, _STRING, _BOOL, _INIT
		PARAM_DEV module_parameter[MAX_NUM_PARAMETER_PID] =
		{
			{0x01, _UINT16, MAX_NUM_PARAMETER_PID	, 0, 0, 	true, "Number of PID Module Parameters"}, // every Module needs this parameter with number of
			{0x10, _FLOAT, 	{.f32=50.0}				, 0, 10000, false, "P-Term"}, // every Module needs this parameter with number of
			{0x11, _FLOAT, 	{.f32=5.0}				, 0, 100, 	false, "I-Term (Tn)"}, // every Module needs this parameter with number of
			{0x12, _FLOAT, 	{.f32=0.0}				, 0, 100, 	false, "D-Term (Tv)"}, // every Module needs this parameter with number of
			{0x15, _FLOAT, 	{.f32=2.0}				, 0, 10, 	false, "Control Out Limit"}, // every Module needs this parameter with number of
			{0x20, _FLOAT, 	{.f32=10.0}				, 0, 10000, false, "P-Term FOC"},	// KP [A/rad]
			{0x21, _FLOAT, 	{.f32=0.0055}				, 0, 100, 	false, "I-Term (Tn) FOC"},	// 1/Ki [rad*s/A]
			{0x22, _FLOAT, 	{.f32=0.06}				, 0, 100, 	false, "D-Term (Tv) FOC"},	// Kd [A*s/rad]
			{0x25, _FLOAT, 	{.f32=1.5}				, 0, 10, 	false, "Iq Max FOC"}	// [A]
		};

		float	error;
		float	error_1;
		float	pTerm;
		float	iTerm;
		float	dTerm;
		float	pTermFOC;
		float	iTermFOC;
		float	dTermFOC;
		float	iq_max;
		float	foc_pos_step;	// additional step on FOC position setpoint (step response test)
		float	foc_pos_set;	// effective FOC position setpoint (for data recorder)
		float	pid_y_P;
		float	pid_y_I;
		float	pid_y_D;
		float	pid_y;
		float	pid_y_max;
};

#endif
