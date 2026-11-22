
MYMOD_VERSION = 1.0
MYMOD_SITE = $(BR2_EXTERNAL_MYMOD_PATH)/package/mymod/src
MYMOD_SITE_METHOD = local

$(eval $(kernel-module))
$(eval $(generic-package))
