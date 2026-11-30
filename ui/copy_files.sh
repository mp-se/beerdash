#!/bin/bash

# Used to copy the views and tests that are standard across all my projects

# Module Files
cp ../../gravitymon/ui/src/modules/firmwareCheck.js ./src/modules/firmwareCheck.js
cp ../../gravitymon/ui/src/modules/__tests__/firmwareCheck.test.js ./src/modules/__tests__/firmwareCheck.test.js

# Fragment Components and Tests
for f in AdvancedFilesFragment ListFilesFragment EnableCorsFragment; do
  cp ../../gravitymon/ui/src/fragments/$f.vue ./src/fragments/$f.vue
  cp ../../gravitymon/ui/src/fragments/__tests__/$f.test.js ./src/fragments/__tests__/$f.test.js
done

# View Components and Tests
for f in FirmwareView SerialView NotFoundView DeviceWifiView DeviceWifi2View; do
  cp ../../gravitymon/ui/src/views/$f.vue ./src/views/$f.vue
  cp ../../gravitymon/ui/src/views/__tests__/$f.test.js ./src/views/__tests__/$f.test.js
done

echo "Components and tests synced from gravitymon"
