import { vi } from 'vitest'
import { config as vtConfig } from '@vue/test-utils'
import i18n from '@/modules/i18n'

class LocalStorageMock {
  constructor() {
    this.store = {}
  }

  clear() {
    this.store = {}
  }

  getItem(key) {
    return this.store[key] || null
  }

  setItem(key, value) {
    this.store[key] = String(value)
  }

  removeItem(key) {
    delete this.store[key]
  }

  get length() {
    return Object.keys(this.store).length
  }

  key(index) {
    const keys = Object.keys(this.store)
    return keys[index] || null
  }
}

Object.defineProperty(window, 'localStorage', {
  value: new LocalStorageMock()
})

vi.mock('@/modules/configStore', () => ({
  useConfigStore: vi.fn(() => ({
    id: 'test-id',
    mdns: 'beerdash-test',
    temp_unit: 'C',
    locale: 'en',
    dark_mode: false,
    wifi_portal_timeout: 0,
    wifi_connect_timeout: 0,
    wifi_ssid: '',
    wifi_ssid2: '',
    wifi_pass: '',
    wifi_pass2: '',
    wifi_direct_ssid: '',
    wifi_direct_pass: '',
    wifi_scan_ap: false,
    refresh_interval: 15,
    toJson: vi.fn(),
    load: vi.fn(async () => true),
    sendConfig: vi.fn(async () => true),
    saveAll: vi.fn(async () => true),
    refreshDisplay: vi.fn(async () => true),
    restart: vi.fn(async () => true),
    runWifiScan: vi.fn(async () => ({ success: true, data: { networks: [] } })),
    sendFilesystemRequest: vi.fn((data, callback) => {
      if (data.command === 'get') callback(true, '')
      else callback(true)
    }),
    $state: {},
    $subscribe: vi.fn()
  }))
}))

vi.mock('@/modules/globalStore', () => ({
  useGlobalStore: vi.fn(() => ({
    id: 'test-id',
    initialized: true,
    disabled: false,
    configChanged: false,
    messageError: '',
    messageWarning: '',
    messageSuccess: '',
    messageInfo: '',
    platform: 'ESP32',
    board: 'ESP32S3_EPAPER_397',
    app_ver: '0.1.0',
    app_build: '42',
    firmware_file: '',
    ui: {
      enableManualWifiEntry: false,
      enableScanForStrongestAp: true,
      enableFirmwareDetails: true
    },
    feature: {
      kegs_max: 4
    },
    clearMessages: vi.fn(),
    load: vi.fn(async () => true),
    uiVersion: '0.1.0-test',
    uiBuild: '1',
    isError: false,
    isWarning: false,
    isSuccess: false,
    isInfo: false,
    $state: {}
  }))
}))

vi.mock('@/modules/statusStore', () => ({
  useStatusStore: vi.fn(() => ({
    id: 'test-id',
    rssi: -50,
    mdns: 'beerdash-test',
    wifi_ssid: 'test-ssid',
    ip: '192.168.1.100',
    total_heap: 64,
    free_heap: 32,
    wifi_setup: false,
    connected: true,
    display_updated_age: 120,
    kegs: [],
    load: vi.fn(async () => true),
    $state: {}
  }))
}))

vi.mock('@mp-se/espframework-ui-components', () => {
  const blockStub = { template: '<div><slot /></div>' }
  const inlineStub = { template: '<span />' }

  return {
    logError: vi.fn(),
    logDebug: vi.fn(),
    logInfo: vi.fn(),
    version: 'test-1.0.0',
    tempToF: (c) => (c * 9) / 5 + 32,
    tempToC: (f) => ((f - 32) * 5) / 9,
    psiToBar: (psi) => psi * 0.0689476,
    psiToKPa: (psi) => psi * 6.89476,
    barToPsi: (bar) => bar / 0.0689476,
    kpaToPsi: (kpa) => kpa / 6.89476,
    roundVal: (value, precision) => parseFloat(Number(value).toFixed(precision)),
    validateCurrentForm: vi.fn(() => true),
    isValidJson: vi.fn(() => true),
    isValidFormData: vi.fn(() => true),
    isValidMqttData: vi.fn(() => true),
    useTimers: () => ({
      createInterval: vi.fn(() => ({ start: vi.fn(), stop: vi.fn() })),
      clearManagedInterval: vi.fn(),
      createTimeout: vi.fn((cb) => setTimeout(cb, 0))
    }),
    useFetch: () => ({
      managedFetch: vi.fn(async () => ({}))
    }),
    sharedHttpClient: {
      auth: vi.fn(async () => true),
      ping: vi.fn(async () => true),
      getJson: vi.fn(async () => ({})),
      postJson: vi.fn(async () => ({})),
      putJson: vi.fn(async () => ({})),
      deleteJson: vi.fn(async () => ({})),
      request: vi.fn(async () => ({
        json: async () => ({})
      })),
      filesystemRequest: vi.fn(async () => ({ success: false })),
      uploadFile: vi.fn(async () => ({ success: true })),
      createWebSocket: vi.fn((path, handlers = {}) => {
        const ws = {
          close: () => {
            if (handlers.onClose) handlers.onClose()
          },
          socketGetter: () => ({
            close: () => {
              if (handlers.onClose) handlers.onClose()
            },
            send: (data) => {
              if (handlers.onMessage) handlers.onMessage({ data })
            }
          })
        }

        if (handlers.onOpen) handlers.onOpen()
        return ws
      })
    },
    BsMessage: blockStub,
    BsCard: blockStub,
    BsFileUpload: blockStub,
    BsProgress: blockStub,
    BsInputBase: blockStub,
    BsInputText: blockStub,
    BsInputReadonly: blockStub,
    BsSelect: blockStub,
    BsInputTextArea: blockStub,
    BsInputNumber: blockStub,
    BsInputSwitch: blockStub,
    BsInputRadio: blockStub,
    BsDropdown: blockStub,
    BsModal: blockStub,
    BsModalConfirm: blockStub,
    BsInputTextAreaFormat: blockStub,
    BsMenuBar: blockStub,
    BsFooter: blockStub,
    BsInput: blockStub,
    BsButton: blockStub,
    IconHome: inlineStub,
    IconTools: inlineStub,
    IconGraphUpArrow: inlineStub,
    IconCloudUpArrow: inlineStub,
    IconUpArrow: inlineStub,
    IconCpu: inlineStub,
    IconWifi: inlineStub,
    IconEye: inlineStub,
    IconEyeSlash: inlineStub,
    IconCheckCircle: inlineStub,
    IconXCircle: inlineStub,
    IconExclamationTriangle: inlineStub,
    IconInfoCircle: inlineStub
  }
})

globalThis.import = {
  meta: {
    env: {
      VITE_APP_VERSION: '0.1.0-test',
      VITE_APP_BUILD: '1',
      BASE_URL: '/'
    }
  }
}

vtConfig.global = vtConfig.global || {}
vtConfig.global.components = vtConfig.global.components || {}
vtConfig.global.plugins = vtConfig.global.plugins || []
vtConfig.global.plugins.push(i18n)

const uiStubs = [
  'BsInputReadonly',
  'BsInputNumber',
  'BsProgress',
  'BsFileUpload',
  'BsModalConfirm',
  'BsInput',
  'BsButton',
  'BsMessage',
  'BsCard',
  'BsInputText',
  'BsInputSwitch',
  'BsInputRadio',
  'BsDropdown',
  'BsModal',
  'BsInputTextAreaFormat',
  'BsSelect',
  'BsMenuBar',
  'BsFooter',
  'router-link',
  'router-view',
  'ListFilesFragment',
  'AdvancedFilesFragment',
  'EnableCorsFragment'
]

uiStubs.forEach((name) => {
  vtConfig.global.components[name] = {
    template: '<div />'
  }
})
