#ifndef _AK_AUDIO_CONFIG_H_
#define _AK_AUDIO_CONFIG_H_
#define ENABLE (1)
#define DISABLE (0)

#include "ak_common_audio.h"

/* set ai param */
struct ak_audio_nr_attr   default_ai_nr_attr   = {-25, 0, 1};
struct ak_audio_agc_attr  default_ai_agc_attr  = {16384, 4, 0, 40, 0, 1};
struct ak_audio_aec_attr  default_ai_aec_attr  = {0, 409, 102, 0, 512, 1, 0};
struct ak_audio_aslc_attr default_ai_aslc_attr = {32768, 1, 0};

struct ak_audio_eq_attr default_ai_eq_attr = {
    0,
    0,
    {50, 63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {717, 717, 717, 717, 717, 717, 717, 717, 717, 717},
    {TYPE_HPF, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1},
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

/* set ao param */
struct ak_audio_nr_attr   default_ao_nr_attr   = {-25, 0, 1};
struct ak_audio_aslc_attr default_ao_aslc_attr = {9830, 1, 0};
struct ak_audio_eq_attr   default_ao_eq_attr   = {
    0,
    0,
    {50, 63, 125, 250, 500, 1000, 2000, 4000, 8000, 16000},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {717, 717, 717, 717, 717, 717, 717, 717, 717, 717},
    {TYPE_HPF, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1, TYPE_PF1},
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};



#endif

