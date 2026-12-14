#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void fe10_cloud_init(const char* local_dir);
void fe10_cloud_saved(const char* local_path);
void fe10_cloud_status(char* status, int length, char* directory, int directory_length);
const char* fe10_cloud_unavailable(void); /* nullptr when a sync folder is available */

#ifdef __cplusplus
}

namespace fe10::cloud {
inline constexpr char key[] = "cloud.saves";
inline constexpr char help[] = "Sync saves when a game session starts and after each save. Changes apply next session.";
}
#endif
