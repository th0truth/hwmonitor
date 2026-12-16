#pragma once

#include "base.h"

#define GROQ_DEFAULT_MODEL "openai/gpt-oss-20b"
#define GROQ_API_URL "https://api.groq.com/openai/v1/chat/completions"

bool groq_analyze_hardware(const char *hardware_json, const char *user_prompt);
