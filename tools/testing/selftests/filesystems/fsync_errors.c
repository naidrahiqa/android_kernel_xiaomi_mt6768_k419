// SPDX-License-Identifier: GPL-2.0
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <unistd.h>

#include "../kselftest.h"

static void check_error(const char *name, int (*sync_fn)(int), int fd,
			int expected)
{
	int ret, error;

	errno = 0;
	ret = sync_fn(fd);
	error = errno;
	if (ret == -1 && error == expected)
		ksft_test_result_pass("%s(%d) reports errno %d\n", name, fd,
				      expected);
	else
		ksft_test_result_fail("%s(%d): ret=%d errno=%d, expected -1/%d\n",
				      name, fd, ret, error, expected);
}

int main(void)
{
	int pipefd[2];

	ksft_print_header();
	if (pipe(pipefd))
		ksft_exit_fail_msg("pipe failed: %m\n");

	check_error("fsync", fsync, -1, EBADF);
	check_error("fdatasync", fdatasync, -1, EBADF);
	check_error("fsync", fsync, pipefd[0], EINVAL);
	check_error("fdatasync", fdatasync, pipefd[0], EINVAL);
	check_error("fsync", fsync, pipefd[1], EINVAL);
	check_error("fdatasync", fdatasync, pipefd[1], EINVAL);
	close(pipefd[0]);
	close(pipefd[1]);

	if (ksft_get_fail_cnt())
		return ksft_exit_fail();
	return ksft_exit_pass();
}
