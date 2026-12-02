#include "repeater1_pedal_rev2.h"

namespace repeater1_pedal_rev2 {

/****************************************************************************************
Copyright (c) 2023 Cycling '74

The code that Max generates automatically and that end users are capable of
exporting and using, and any associated documentation files (the “Software”)
is a work of authorship for which Cycling '74 is the author and owner for
copyright purposes.

This Software is dual-licensed either under the terms of the Cycling '74
License for Max-Generated Code for Export, or alternatively under the terms
of the General Public License (GPL) Version 3. You may use the Software
according to either of these licenses as it is most appropriate for your
project on a case-by-case basis (proprietary or not).

A) Cycling '74 License for Max-Generated Code for Export

A license is hereby granted, free of charge, to any person obtaining a copy
of the Software (“Licensee”) to use, copy, modify, merge, publish, and
distribute copies of the Software, and to permit persons to whom the Software
is furnished to do so, subject to the following conditions:

The Software is licensed to Licensee for all uses that do not include the sale,
sublicensing, or commercial distribution of software that incorporates this
source code. This means that the Licensee is free to use this software for
educational, research, and prototyping purposes, to create musical or other
creative works with software that incorporates this source code, or any other
use that does not constitute selling software that makes use of this source
code. Commercial distribution also includes the packaging of free software with
other paid software, hardware, or software-provided commercial services.

For entities with UNDER 200k USD in annual revenue or funding, a license is hereby
granted, free of charge, for the sale, sublicensing, or commercial distribution
of software that incorporates this source code, for as long as the entity's
annual revenue remains below 200k USD annual revenue or funding.

For entities with OVER 200k USD in annual revenue or funding interested in the
sale, sublicensing, or commercial distribution of software that incorporates
this source code, please send inquiries to licensing (at) cycling74.com.

The above copyright notice and this license shall be included in all copies or
substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Please see
https://support.cycling74.com/hc/en-us/articles/360050779193-Gen-Code-Export-Licensing-FAQ
for additional information

B) General Public License Version 3 (GPLv3)
Details of the GPLv3 license can be found at: https://www.gnu.org/licenses/gpl-3.0.html
****************************************************************************************/

// global noise generator
Noise noise;
static const int GENLIB_LOOPCOUNT_BAIL = 100000;


// The State struct contains all the state and procedures for the gendsp kernel
typedef struct State {
	CommonState __commonstate;
	Change __m_change_41;
	DCBlock __m_dcblock_36;
	Data m_length_data_17;
	Data m_offset_data_16;
	Data m_segment_data_18;
	Data m_rms_data_15;
	Sah __m_sah_34;
	Sah __m_sah_75;
	int __exception;
	int vectorsize;
	t_sample m_knob_26;
	t_sample m_sw_25;
	t_sample m_sw_24;
	t_sample m_sw_23;
	t_sample m_knob_27;
	t_sample m_knob_28;
	t_sample m_sw_29;
	t_sample m_knob_30;
	t_sample samplerate;
	t_sample m_sw_22;
	t_sample m_sw_33;
	t_sample m_knob_31;
	t_sample m_sw_32;
	t_sample m_play_rms_5;
	t_sample m_knob_21;
	t_sample m_history_19;
	t_sample m_crossing_count_10;
	t_sample m_write_index_11;
	t_sample m_play_segment_9;
	t_sample m_play_len_7;
	t_sample m_play_index_8;
	t_sample m_sw_20;
	t_sample m_write_segment_12;
	t_sample m_capture_14;
	t_sample m_history_1;
	t_sample m_freq_13;
	t_sample m_total_length_2;
	t_sample m_prev_input_4;
	t_sample m_energy_sum_3;
	t_sample m_play_offset_6;
	// re-initialize all member variables;
	inline void reset(t_param __sr, int __vs) {
		__exception = 0;
		vectorsize = __vs;
		samplerate = __sr;
		m_history_1 = ((int)0);
		m_total_length_2 = ((int)0);
		m_energy_sum_3 = ((int)0);
		m_prev_input_4 = ((int)0);
		m_play_rms_5 = ((t_sample)0.1);
		m_play_offset_6 = ((int)0);
		m_play_len_7 = ((int)0);
		m_play_index_8 = ((int)0);
		m_play_segment_9 = ((int)0);
		m_crossing_count_10 = ((int)0);
		m_write_index_11 = ((int)0);
		m_write_segment_12 = ((int)1);
		m_freq_13 = ((int)220);
		m_capture_14 = ((int)1);
		m_rms_data_15.reset("rms_data", ((int)64), ((int)1));
		m_offset_data_16.reset("offset_data", ((int)64), ((int)1));
		m_length_data_17.reset("length_data", ((int)64), ((int)1));
		m_segment_data_18.reset("segment_data", ((int)10004), ((int)64));
		m_history_19 = ((int)0);
		m_sw_20 = ((int)0);
		m_knob_21 = ((int)0);
		m_sw_22 = ((int)0);
		m_sw_23 = ((int)0);
		m_sw_24 = ((int)0);
		m_sw_25 = ((int)0);
		m_knob_26 = ((int)0);
		m_knob_27 = ((int)0);
		m_knob_28 = ((int)0);
		m_sw_29 = ((int)0);
		m_knob_30 = ((int)0);
		m_knob_31 = ((int)0);
		m_sw_32 = ((int)0);
		m_sw_33 = ((int)0);
		__m_sah_34.reset(0);
		__m_dcblock_36.reset();
		__m_change_41.reset(0);
		__m_sah_75.reset(0);
		genlib_reset_complete(this);
		
	};
	// the signal processing routine;
	inline int perform(t_sample ** __ins, t_sample ** __outs, int __n) {
		vectorsize = __n;
		const t_sample * __in1 = __ins[0];
		t_sample * __out1 = __outs[0];
		t_sample * __out2 = __outs[1];
		t_sample * __out3 = __outs[2];
		t_sample * __out4 = __outs[3];
		if (__exception) {
			return __exception;
			
		} else if (( (__in1 == 0) || (__out1 == 0) || (__out2 == 0) || (__out3 == 0) || (__out4 == 0) )) {
			__exception = GENLIB_ERR_NULL_BUFFER;
			return __exception;
			
		};
		t_sample sub_4847 = (m_knob_27 - ((int)0));
		t_sample scale_4844 = ((safepow((sub_4847 * ((t_sample)1)), ((int)1)) * ((int)15)) + ((int)1));
		t_sample scale_3673 = scale_4844;
		t_sample sub_4851 = (m_knob_26 - ((int)0));
		t_sample scale_4848 = ((safepow((sub_4851 * ((t_sample)1)), ((int)1)) * ((int)19)) + ((int)1));
		t_sample sub_4855 = (m_knob_30 - ((int)0));
		t_sample scale_4852 = ((safepow((sub_4855 * ((t_sample)1)), ((int)3)) * ((int)4984)) + ((int)16));
		int switch_3668 = (m_sw_32 ? ((int)0) : ((int)1));
		int switch_3667 = (m_sw_29 ? ((int)2) : ((int)1));
		int add_3662 = (switch_3668 + switch_3667);
		int sub_3653 = (add_3662 - ((int)1));
		int switch_3660 = (m_sw_24 ? ((int)0) : ((int)1));
		int switch_3659 = (m_sw_20 ? ((int)2) : ((int)1));
		int add_3654 = (switch_3660 + switch_3659);
		int sub_3652 = (add_3654 - ((int)1));
		int switch_4053 = (m_sw_23 ? ((int)0) : ((int)1));
		int switch_4052 = (m_sw_25 ? ((int)2) : ((int)1));
		int add_4047 = (switch_4053 + switch_4052);
		int sub_4046 = (add_4047 - ((int)1));
		t_sample add_3700 = (m_sw_33 + ((int)1));
		t_sample choice_35 = int(add_3700);
		t_sample gate_3701 = (((choice_35 >= 1) && (choice_35 < 2)) ? ((int)1) : 0);
		t_sample gate_3702 = ((choice_35 >= 2) ? ((int)1) : 0);
		t_sample sub_4859 = (m_knob_28 - ((int)0));
		t_sample scale_4856 = ((safepow((sub_4859 * ((t_sample)1)), ((int)3)) * ((int)9984)) + ((int)16));
		t_sample mul_3670 = (scale_4852 * ((int)2));
		t_sample max_3672 = ((scale_4856 < mul_3670) ? mul_3670 : scale_4856);
		t_sample min_3671 = ((((int)10000) < max_3672) ? ((int)10000) : max_3672);
		t_sample sub_4863 = (m_knob_31 - ((int)0));
		t_sample scale_4860 = ((safepow((sub_4863 * ((t_sample)1)), ((int)1)) * ((int)2)) + (-1));
		t_sample scale_3707 = scale_4860;
		int sign_3692 = ((scale_3707 > 0) ? 1 : ((scale_3707 < 0) ? -1 : 0));
		t_sample abs_3696 = fabs(scale_3707);
		t_sample sub_3695 = (abs_3696 - ((t_sample)0.2));
		t_sample max_3694 = ((sub_3695 < ((int)0)) ? ((int)0) : sub_3695);
		t_sample div_3693 = (max_3694 * ((t_sample)1.25));
		t_sample mul_3691 = (div_3693 * sign_3692);
		t_sample gen_3697 = mul_3691;
		t_sample pow_3709 = safepow(((int)16), gen_3697);
		t_sample mul_3710 = (((int)1) * pow_3709);
		int segment_data_dim = m_segment_data_18.dim;
		int segment_data_channels = m_segment_data_18.channels;
		int num_segments = segment_data_channels;
		t_sample crossKnob = scale_3673;
		t_sample rateKnob = mul_3710;
		t_sample hold = m_sw_33;
		int playmode = sub_3653;
		int pitchedmode = sub_3652;
		int loopmode = sub_4046;
		t_sample max_length = min_3671;
		t_sample rate = rateKnob;
		t_sample crossings = crossKnob;
		t_sample repeats = scale_4848;
		t_sample sub_4867 = (m_knob_21 - ((int)0));
		t_sample scale_4864 = ((safepow((sub_4867 * ((t_sample)1)), ((int)1)) * ((int)1)) + ((int)0));
		t_sample clamp_3688 = ((scale_4864 <= ((int)0)) ? ((int)0) : ((scale_4864 >= ((int)1)) ? ((int)1) : scale_4864));
		t_sample sqrt_3686 = sqrt(clamp_3688);
		t_sample rsub_3687 = (((int)1) - clamp_3688);
		t_sample sqrt_3685 = sqrt(rsub_3687);
		// the main sample loop;
		while ((__n--)) {
			const t_sample in1 = (*(__in1++));
			t_sample sah_3677 = __m_sah_34(m_history_19, m_sw_22, ((int)0));
			t_sample gen_3704 = sah_3677;
			t_sample rsub_3675 = (((int)1) - sah_3677);
			t_sample history_3676_next_3678 = fixdenorm(rsub_3675);
			t_sample out3 = gen_3704;
			t_sample out4 = gate_3701;
			t_sample unbiased_input = __m_dcblock_36(in1);
			m_energy_sum_3 = (m_energy_sum_3 + (unbiased_input * unbiased_input));
			m_write_index_11 = (m_write_index_11 + ((int)1));
			int channel_trunc_37 = fixnan(floor(m_write_segment_12));
			bool chan_ignore_38 = ((channel_trunc_37 < 0) || (channel_trunc_37 >= segment_data_channels));
			int index_trunc_39 = fixnan(floor(m_write_index_11));
			bool index_ignore_40 = ((index_trunc_39 >= segment_data_dim) || (index_trunc_39 < 0));
			if ((!(chan_ignore_38 || index_ignore_40))) {
				m_segment_data_18.write(unbiased_input, index_trunc_39, channel_trunc_37);
				
			};
			int is_crossing = (__m_change_41((unbiased_input > ((int)0))) > ((int)0));
			if (is_crossing) {
				if ((m_write_index_11 > max_length)) {
					m_crossing_count_10 = ((int)0);
					m_write_index_11 = ((int)0);
					
				} else {
					m_crossing_count_10 = (m_crossing_count_10 + ((int)1));
					int is_complete = ((m_capture_14 && (m_crossing_count_10 >= crossings)) && (m_write_index_11 >= scale_4852));
					if (is_complete) {
						t_sample offset = safediv(m_prev_input_4, (m_prev_input_4 - unbiased_input));
						int offset_data_dim = m_offset_data_16.dim;
						int offset_data_channels = m_offset_data_16.channels;
						int index_trunc_42 = fixnan(floor(m_write_segment_12));
						bool index_ignore_43 = ((index_trunc_42 >= offset_data_dim) || (index_trunc_42 < 0));
						// samples offset_data channel 1;
						t_sample prev_offset = (index_ignore_43 ? 0 : m_offset_data_16.read(index_trunc_42, 0));
						t_sample len = (((m_write_index_11 + offset) - prev_offset) - ((int)1));
						int length_data_dim = m_length_data_17.dim;
						int length_data_channels = m_length_data_17.channels;
						int index_trunc_44 = fixnan(floor(m_write_segment_12));
						bool index_ignore_45 = ((index_trunc_44 >= length_data_dim) || (index_trunc_44 < 0));
						// samples length_data channel 1;
						t_sample prev_length = (index_ignore_45 ? 0 : m_length_data_17.read(index_trunc_44, 0));
						m_total_length_2 = ((m_total_length_2 - prev_length) + len);
						int index_trunc_46 = fixnan(floor(m_write_segment_12));
						bool index_ignore_47 = ((index_trunc_46 >= length_data_dim) || (index_trunc_46 < 0));
						if ((!index_ignore_47)) {
							m_length_data_17.write(len, index_trunc_46, 0);
							
						};
						t_sample rms = sqrt(safediv(m_energy_sum_3, floor(len)));
						int rms_data_dim = m_rms_data_15.dim;
						int rms_data_channels = m_rms_data_15.channels;
						int index_trunc_48 = fixnan(floor(m_write_segment_12));
						bool index_ignore_49 = ((index_trunc_48 >= rms_data_dim) || (index_trunc_48 < 0));
						if ((!index_ignore_49)) {
							m_rms_data_15.write(rms, index_trunc_48, 0);
							
						};
						m_crossing_count_10 = ((int)0);
						m_energy_sum_3 = ((int)0);
						m_write_segment_12 = wrap((m_write_segment_12 + ((int)1)), ((int)0), num_segments);
						if ((m_write_segment_12 == m_play_segment_9)) {
							m_write_segment_12 = wrap((m_write_segment_12 + ((int)1)), ((int)0), num_segments);
							
						};
						int index_trunc_50 = fixnan(floor(m_write_segment_12));
						bool index_ignore_51 = ((index_trunc_50 >= offset_data_dim) || (index_trunc_50 < 0));
						if ((!index_ignore_51)) {
							m_offset_data_16.write(offset, index_trunc_50, 0);
							
						};
						int channel_trunc_52 = fixnan(floor(m_write_segment_12));
						bool chan_ignore_53 = ((channel_trunc_52 < 0) || (channel_trunc_52 >= segment_data_channels));
						if ((!chan_ignore_53)) {
							m_segment_data_18.write(m_prev_input_4, 0, channel_trunc_52);
							
						};
						int channel_trunc_54 = fixnan(floor(m_write_segment_12));
						bool chan_ignore_55 = ((channel_trunc_54 < 0) || (channel_trunc_54 >= segment_data_channels));
						bool index_ignore_56 = (((int)1) >= segment_data_dim);
						if ((!(chan_ignore_55 || index_ignore_56))) {
							m_segment_data_18.write(unbiased_input, ((int)1), channel_trunc_54);
							
						};
						m_write_index_11 = ((int)1);
						
					};
					
				};
				
			};
			m_prev_input_4 = unbiased_input;
			t_sample r = rate;
			if ((pitchedmode < ((int)1))) {
				
			} else {
				if ((pitchedmode < ((int)2))) {
					t_sample d = safediv(m_play_index_8, m_play_len_7);
					r = (rate * ((((int)1) < d) ? d : ((int)1)));
					
				} else {
					if ((pitchedmode < ((int)3))) {
						t_sample d = ceil(safediv(m_play_index_8, m_play_len_7));
						t_sample maxb_57 = (d * d);
						r = safediv(rate, ((((int)1) < maxb_57) ? maxb_57 : ((int)1)));
						
					} else {
						r = safediv((m_freq_13 * m_play_len_7), (samplerate * crossings));
						
					};
					
				};
				
			};
			m_play_index_8 = (m_play_index_8 + r);
			t_sample actual_play_index = wrap(m_play_index_8, ((int)0), m_play_len_7);
			if ((loopmode >= ((int)2))) {
				actual_play_index = ((m_play_index_8 <= ((int)0)) ? ((int)0) : ((m_play_index_8 >= m_play_len_7) ? m_play_len_7 : m_play_index_8));
				
			} else {
				if ((loopmode >= ((int)1))) {
					actual_play_index = fold(m_play_index_8, ((int)0), m_play_len_7);
					
				};
				
			};
			int index_trunc_58 = fixnan(floor((m_play_offset_6 + actual_play_index)));
			double index_fract_59 = ((m_play_offset_6 + actual_play_index) - index_trunc_58);
			int index_trunc_60 = (index_trunc_58 + 1);
			bool index_ignore_61 = ((index_trunc_58 >= segment_data_dim) || (index_trunc_58 < 0));
			bool index_ignore_62 = ((index_trunc_60 >= segment_data_dim) || (index_trunc_60 < 0));
			// samples segment_data channel 1;
			int chan_63 = m_play_segment_9;
			bool chan_ignore_64 = ((chan_63 < 0) || (chan_63 >= segment_data_channels));
			double read_segment_data_65 = ((chan_ignore_64 || index_ignore_61) ? 0 : m_segment_data_18.read(index_trunc_58, chan_63));
			double read_segment_data_66 = ((chan_ignore_64 || index_ignore_62) ? 0 : m_segment_data_18.read(index_trunc_60, chan_63));
			double readinterp_67 = linear_interp(index_fract_59, read_segment_data_65, read_segment_data_66);
			t_sample expr_4670 = readinterp_67;
			if ((m_play_index_8 >= (m_play_len_7 * floor(repeats)))) {
				m_play_index_8 = actual_play_index;
				if ((!hold)) {
					if ((playmode < ((int)1))) {
						m_play_segment_9 = wrap((m_play_segment_9 + ((int)1)), ((int)0), num_segments);
						if ((m_write_segment_12 == m_play_segment_9)) {
							m_play_segment_9 = wrap((m_write_segment_12 + ((int)1)), ((int)0), num_segments);
							
						};
						
					} else {
						if ((playmode < ((int)2))) {
							m_play_segment_9 = wrap((m_play_segment_9 - ((int)1)), ((int)0), num_segments);
							if ((m_write_segment_12 == m_play_segment_9)) {
								m_play_segment_9 = wrap((m_write_segment_12 - ((int)1)), ((int)0), num_segments);
								
							};
							
						} else {
							if ((playmode < ((int)3))) {
								t_sample sign_68 = noise();
								t_sample direction = ((sign_68 > 0) ? 1 : ((sign_68 < 0) ? -1 : 0));
								m_play_segment_9 = wrap((m_play_segment_9 + direction), ((int)0), num_segments);
								if ((m_write_segment_12 == m_play_segment_9)) {
									m_play_segment_9 = wrap((m_write_segment_12 + direction), ((int)0), num_segments);
									
								};
								
							} else {
								if ((playmode < ((int)4))) {
									t_sample direction = (((int)1) + ceil(((num_segments * (noise() + ((int)1))) * ((t_sample)0.5))));
									m_play_segment_9 = wrap((m_play_segment_9 + direction), ((int)0), num_segments);
									if ((m_write_segment_12 == m_play_segment_9)) {
										m_play_segment_9 = wrap((m_write_segment_12 - ((int)1)), ((int)0), num_segments);
										
									};
									
								} else {
									m_play_segment_9 = wrap((m_write_segment_12 - ((int)1)), ((int)0), num_segments);
									
								};
								
							};
							
						};
						
					};
					int length_data_dim = m_length_data_17.dim;
					int length_data_channels = m_length_data_17.channels;
					int index_trunc_69 = fixnan(floor(m_play_segment_9));
					bool index_ignore_70 = ((index_trunc_69 >= length_data_dim) || (index_trunc_69 < 0));
					// samples length_data channel 1;
					m_play_len_7 = (index_ignore_70 ? 0 : m_length_data_17.read(index_trunc_69, 0));
					int offset_data_dim = m_offset_data_16.dim;
					int offset_data_channels = m_offset_data_16.channels;
					int index_trunc_71 = fixnan(floor(m_play_segment_9));
					bool index_ignore_72 = ((index_trunc_71 >= offset_data_dim) || (index_trunc_71 < 0));
					// samples offset_data channel 1;
					m_play_offset_6 = (index_ignore_72 ? 0 : m_offset_data_16.read(index_trunc_71, 0));
					int rms_data_dim = m_rms_data_15.dim;
					int rms_data_channels = m_rms_data_15.channels;
					int index_trunc_73 = fixnan(floor(m_play_segment_9));
					bool index_ignore_74 = ((index_trunc_73 >= rms_data_dim) || (index_trunc_73 < 0));
					// samples rms_data channel 1;
					m_play_rms_5 = (index_ignore_74 ? 0 : m_rms_data_15.read(index_trunc_73, 0));
					
				};
				
			};
			t_sample sah_4671 = __m_sah_75(m_history_1, m_sw_22, ((int)0));
			t_sample gen_3679 = sah_4671;
			t_sample rsub_4674 = (((int)1) - sah_4671);
			t_sample history_3676_next_4672 = fixdenorm(rsub_4674);
			int not_3674 = (!gen_3679);
			t_sample mul_3683 = (sqrt_3686 * expr_4670);
			t_sample mul_3684 = (sqrt_3685 * in1);
			t_sample add_3689 = (mul_3684 + mul_3683);
			t_sample switch_3680 = (not_3674 ? add_3689 : in1);
			t_sample add_3703 = (switch_3680 + ((int)0));
			t_sample out2 = add_3703;
			t_sample out1 = add_3703;
			m_history_19 = history_3676_next_3678;
			m_history_1 = history_3676_next_4672;
			// assign results to output buffer;
			(*(__out1++)) = out1;
			(*(__out2++)) = out2;
			(*(__out3++)) = out3;
			(*(__out4++)) = out4;
			
		};
		return __exception;
		
	};
	inline void set_freq(t_param _value) {
		m_freq_13 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_capture(t_param _value) {
		m_capture_14 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_rms_data(void * _value) {
		m_rms_data_15.setbuffer(_value);
	};
	inline void set_offset_data(void * _value) {
		m_offset_data_16.setbuffer(_value);
	};
	inline void set_length_data(void * _value) {
		m_length_data_17.setbuffer(_value);
	};
	inline void set_segment_data(void * _value) {
		m_segment_data_18.setbuffer(_value);
	};
	inline void set_sw4(t_param _value) {
		m_sw_20 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob4(t_param _value) {
		m_knob_21 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw7(t_param _value) {
		m_sw_22 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw5(t_param _value) {
		m_sw_23 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw3(t_param _value) {
		m_sw_24 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw6(t_param _value) {
		m_sw_25 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob2(t_param _value) {
		m_knob_26 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob1(t_param _value) {
		m_knob_27 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob6(t_param _value) {
		m_knob_28 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw2(t_param _value) {
		m_sw_29 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob5(t_param _value) {
		m_knob_30 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_knob3(t_param _value) {
		m_knob_31 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw1(t_param _value) {
		m_sw_32 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	inline void set_sw8(t_param _value) {
		m_sw_33 = (_value < 0 ? 0 : (_value > 1 ? 1 : _value));
	};
	
} State;


///
///	Configuration for the genlib API
///

/// Number of signal inputs and outputs

int gen_kernel_numins = 1;
int gen_kernel_numouts = 4;

int num_inputs() { return gen_kernel_numins; }
int num_outputs() { return gen_kernel_numouts; }
int num_params() { return 20; }

/// Assistive lables for the signal inputs and outputs

const char *gen_kernel_innames[] = { "in1" };
const char *gen_kernel_outnames[] = { "out1", "out2", "led1", "led2" };

/// Invoke the signal process of a State object

int perform(CommonState *cself, t_sample **ins, long numins, t_sample **outs, long numouts, long n) {
	State* self = (State *)cself;
	return self->perform(ins, outs, n);
}

/// Reset all parameters and stateful operators of a State object

void reset(CommonState *cself) {
	State* self = (State *)cself;
	self->reset(cself->sr, cself->vs);
}

/// Set a parameter of a State object

void setparameter(CommonState *cself, long index, t_param value, void *ref) {
	State *self = (State *)cself;
	switch (index) {
		case 0: self->set_capture(value); break;
		case 1: self->set_freq(value); break;
		case 2: self->set_knob1(value); break;
		case 3: self->set_knob2(value); break;
		case 4: self->set_knob3(value); break;
		case 5: self->set_knob4(value); break;
		case 6: self->set_knob5(value); break;
		case 7: self->set_knob6(value); break;
		case 8: self->set_length_data(ref); break;
		case 9: self->set_offset_data(ref); break;
		case 10: self->set_rms_data(ref); break;
		case 11: self->set_segment_data(ref); break;
		case 12: self->set_sw1(value); break;
		case 13: self->set_sw2(value); break;
		case 14: self->set_sw3(value); break;
		case 15: self->set_sw4(value); break;
		case 16: self->set_sw5(value); break;
		case 17: self->set_sw6(value); break;
		case 18: self->set_sw7(value); break;
		case 19: self->set_sw8(value); break;
		
		default: break;
	}
}

/// Get the value of a parameter of a State object

void getparameter(CommonState *cself, long index, t_param *value) {
	State *self = (State *)cself;
	switch (index) {
		case 0: *value = self->m_capture_14; break;
		case 1: *value = self->m_freq_13; break;
		case 2: *value = self->m_knob_27; break;
		case 3: *value = self->m_knob_26; break;
		case 4: *value = self->m_knob_31; break;
		case 5: *value = self->m_knob_21; break;
		case 6: *value = self->m_knob_30; break;
		case 7: *value = self->m_knob_28; break;
		
		
		
		
		case 12: *value = self->m_sw_32; break;
		case 13: *value = self->m_sw_29; break;
		case 14: *value = self->m_sw_24; break;
		case 15: *value = self->m_sw_20; break;
		case 16: *value = self->m_sw_23; break;
		case 17: *value = self->m_sw_25; break;
		case 18: *value = self->m_sw_22; break;
		case 19: *value = self->m_sw_33; break;
		
		default: break;
	}
}

/// Get the name of a parameter of a State object

const char *getparametername(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].name;
	}
	return 0;
}

/// Get the minimum value of a parameter of a State object

t_param getparametermin(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].outputmin;
	}
	return 0;
}

/// Get the maximum value of a parameter of a State object

t_param getparametermax(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].outputmax;
	}
	return 0;
}

/// Get parameter of a State object has a minimum and maximum value

char getparameterhasminmax(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].hasminmax;
	}
	return 0;
}

/// Get the units of a parameter of a State object

const char *getparameterunits(CommonState *cself, long index) {
	if (index >= 0 && index < cself->numparams) {
		return cself->params[index].units;
	}
	return 0;
}

/// Get the size of the state of all parameters of a State object

size_t getstatesize(CommonState *cself) {
	return genlib_getstatesize(cself, &getparameter);
}

/// Get the state of all parameters of a State object

short getstate(CommonState *cself, char *state) {
	return genlib_getstate(cself, state, &getparameter);
}

/// set the state of all parameters of a State object

short setstate(CommonState *cself, const char *state) {
	return genlib_setstate(cself, state, &setparameter);
}

/// Allocate and configure a new State object and it's internal CommonState:

void *create(t_param sr, long vs) {
	State *self = new State;
	self->reset(sr, vs);
	ParamInfo *pi;
	self->__commonstate.inputnames = gen_kernel_innames;
	self->__commonstate.outputnames = gen_kernel_outnames;
	self->__commonstate.numins = gen_kernel_numins;
	self->__commonstate.numouts = gen_kernel_numouts;
	self->__commonstate.sr = sr;
	self->__commonstate.vs = vs;
	self->__commonstate.params = (ParamInfo *)genlib_sysmem_newptr(20 * sizeof(ParamInfo));
	self->__commonstate.numparams = 20;
	// initialize parameter 0 ("m_capture_14")
	pi = self->__commonstate.params + 0;
	pi->name = "capture";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_capture_14;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 1 ("m_freq_13")
	pi = self->__commonstate.params + 1;
	pi->name = "freq";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_freq_13;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 2 ("m_knob_27")
	pi = self->__commonstate.params + 2;
	pi->name = "knob1";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_27;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 3 ("m_knob_26")
	pi = self->__commonstate.params + 3;
	pi->name = "knob2";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_26;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 4 ("m_knob_31")
	pi = self->__commonstate.params + 4;
	pi->name = "knob3";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_31;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 5 ("m_knob_21")
	pi = self->__commonstate.params + 5;
	pi->name = "knob4";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_21;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 6 ("m_knob_30")
	pi = self->__commonstate.params + 6;
	pi->name = "knob5";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_30;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 7 ("m_knob_28")
	pi = self->__commonstate.params + 7;
	pi->name = "knob6";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_knob_28;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 8 ("m_length_data_17")
	pi = self->__commonstate.params + 8;
	pi->name = "length_data";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 9 ("m_offset_data_16")
	pi = self->__commonstate.params + 9;
	pi->name = "offset_data";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 10 ("m_rms_data_15")
	pi = self->__commonstate.params + 10;
	pi->name = "rms_data";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 11 ("m_segment_data_18")
	pi = self->__commonstate.params + 11;
	pi->name = "segment_data";
	pi->paramtype = GENLIB_PARAMTYPE_SYM;
	pi->defaultvalue = 0.;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = false;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 12 ("m_sw_32")
	pi = self->__commonstate.params + 12;
	pi->name = "sw1";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_32;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 13 ("m_sw_29")
	pi = self->__commonstate.params + 13;
	pi->name = "sw2";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_29;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 14 ("m_sw_24")
	pi = self->__commonstate.params + 14;
	pi->name = "sw3";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_24;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 15 ("m_sw_20")
	pi = self->__commonstate.params + 15;
	pi->name = "sw4";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_20;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 16 ("m_sw_23")
	pi = self->__commonstate.params + 16;
	pi->name = "sw5";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_23;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 17 ("m_sw_25")
	pi = self->__commonstate.params + 17;
	pi->name = "sw6";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_25;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 18 ("m_sw_22")
	pi = self->__commonstate.params + 18;
	pi->name = "sw7";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_22;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	// initialize parameter 19 ("m_sw_33")
	pi = self->__commonstate.params + 19;
	pi->name = "sw8";
	pi->paramtype = GENLIB_PARAMTYPE_FLOAT;
	pi->defaultvalue = self->m_sw_33;
	pi->defaultref = 0;
	pi->hasinputminmax = false;
	pi->inputmin = 0;
	pi->inputmax = 1;
	pi->hasminmax = true;
	pi->outputmin = 0;
	pi->outputmax = 1;
	pi->exp = 0;
	pi->units = "";		// no units defined
	
	return self;
}

/// Release all resources and memory used by a State object:

void destroy(CommonState *cself) {
	State *self = (State *)cself;
	genlib_sysmem_freeptr(cself->params);
		
	delete self;
}


} // repeater1_pedal_rev2::
