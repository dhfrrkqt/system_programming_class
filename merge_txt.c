#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

// 끝이 .txt인지 확인하는 함수
int is_txt_file(const char *filename) {
    int len = strlen(filename);
    if (len < 4) return 0;         
    return strcmp(filename + len - 4, ".txt") == 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("사용법: %s <source_directory> <output_file>\n", argv[0]);
        exit(1);
    }

    char *source_directory = argv[1];
    char *out_file = argv[2];

    // 1) source_directory 열기
    DIR *dp = opendir(source_directory);

    // 2) output_file 쓰기 모드로 열기
    int out_fd = open(out_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    struct dirent *entry;

    // 3) 디렉터리 내 모든 파일 순회
    while ((entry = readdir(dp)) != NULL) {
        // .txt 파일만 처리
        if (is_txt_file(entry->d_name)) {

            // 전체 경로 생성
            char path[1024];
            snprintf(path, sizeof(path), "%s/%s", source_directory, entry->d_name);

            // 4) 파일 읽기 모드로 열기
            int in_fd = open(path, O_RDONLY);

            char c;
            ssize_t n;

            // 5) 한 바이트씩 읽기
            while ((n = read(in_fd, &c, 1)) > 0) {
                // 6) 공백이 아닐 때만 write
                if (c != ' ') {
                    write(out_fd, &c, 1);
                }
            }

            // 7) 파일 닫기
            close(in_fd);
        }
    }

    // 8) 디렉터리 닫기
    closedir(dp);

    // 9) 출력 파일 닫기
    close(out_fd);

    return 0;
}


