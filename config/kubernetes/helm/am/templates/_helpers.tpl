{{- define "onetick-am.containerSpec" -}}
{{- $container := .container -}}
{{- $pod := .pod -}}
{{- $root := .root -}}
- name: {{ $container.name }}
  image: {{ $container.image }}
  imagePullPolicy: {{ $container.imagePullPolicy }}
  args: ["/bin/sh", "-c", {{ $container.command | quote }}]
  {{- if $container.ports }}
  ports:
    {{- range $container.ports }}
    - name: {{ .name }}
      containerPort: {{ .containerPort }}
      protocol: {{ .protocol }}
    {{- end }}
  {{- end }}
  env:
    {{- range $container.env }}
    - name: {{ .name }}
      value: {{ .value | quote }}
    {{- end }}
    {{- if ne ($container.useServerAddresses | toString) "false" }}
    {{- range $sa := $root.Values.serverAddresses }}
    {{- $saPod := index $root.Values.pods $sa.podKey }}
    {{- if ($saPod.autoscaling).enabled }}
    - name: {{ $sa.name }}
      value: "{{ $root.Release.Name }}-{{ $saPod.name }}.{{ $root.Release.Namespace }}.svc{{- if $sa.port }}:{{ $sa.port }}{{- end }}"
    {{- else }}
    - name: {{ $sa.name }}
      value: "{{- range $i := until ($saPod.replicas | int) }}{{- if $i }},{{- end }}{{ $root.Release.Name }}-{{ $saPod.name }}-{{ $i }}.{{ $root.Release.Name }}-{{ $saPod.name }}-hs.{{ $root.Release.Namespace }}.svc{{- if $sa.port }}:{{ $sa.port }}{{- end }}{{- end }}"
    {{- end }}
    {{- end }}
    {{- end }}
    {{- with $container.extraEnv }}
    {{- toYaml . | nindent 4 }}
    {{- end }}
  volumeMounts:
    {{- range $container.configs }}
    - name: {{ $root.Release.Name }}-{{ $container.name }}-vol
      mountPath: {{ .mountPath }}
      subPath: {{ .name }}
    {{- end }}
    {{- range $container.secrets }}
    - name: {{ $root.Release.Name }}-{{ $container.name }}-vol
      mountPath: {{ .mountPath }}
      subPath: {{ .name }}
    {{- end }}
    {{- range $volKey, $vol := $pod.volumes }}
    - name: {{ $root.Release.Name }}-{{ $pod.name }}-{{ $volKey | kebabcase }}
      mountPath: {{ $vol.mountPath }}
    {{- end }}
  {{- with $container.resources }}
  {{- if or .cpuRequest .memoryRequest .cpuLimit .memoryLimit }}
  resources:
    {{- if or .cpuRequest .memoryRequest }}
    requests:
      {{- if .cpuRequest }}
      cpu: {{ .cpuRequest }}
      {{- end }}
      {{- if .memoryRequest }}
      memory: {{ .memoryRequest }}
      {{- end }}
    {{- end }}
    {{- if or .cpuLimit .memoryLimit }}
    limits:
      {{- if .cpuLimit }}
      cpu: {{ .cpuLimit }}
      {{- end }}
      {{- if .memoryLimit }}
      memory: {{ .memoryLimit }}
      {{- end }}
    {{- end }}
  {{- end }}
  {{- end }}
{{- end -}}

{{- define "onetick-am.containerVolumes" -}}
{{- $container := .container -}}
{{- $pod := .pod -}}
{{- $root := .root -}}
- name: {{ $root.Release.Name }}-{{ $container.name }}-vol
  projected:
    sources:
      {{- if $container.configs }}
      - configMap:
          name: {{ $root.Release.Name }}-{{ $container.name }}-cfg
      {{- end }}
      {{- if $container.secrets }}
      - secret:
          name: {{ $root.Release.Name }}-{{ $container.name }}-sc
      {{- end }}
{{- range $volKey, $vol := $pod.volumes }}
- name: {{ $root.Release.Name }}-{{ $pod.name }}-{{ $volKey | kebabcase }}
  {{- if $vol.emptyDir }}
  emptyDir: {}
  {{- else if $vol.volumeRef }}
  {{- $sv := index $root.Values.volumes $volKey }}
  {{- if or $sv.nfsCsi $sv.efsCsi }}
  persistentVolumeClaim:
    claimName: {{ $root.Release.Name }}-{{ $volKey | kebabcase }}
  {{- else }}
  {{- toYaml $sv | nindent 2 }}
  {{- end }}
  {{- else if $vol.pvc }}
  persistentVolumeClaim:
    claimName: {{ $root.Release.Name }}-{{ $pod.name }}-{{ $volKey | kebabcase }}
  {{- else }}
  {{- toYaml (omit $vol "mountPath") | nindent 2 }}
  {{- end }}
{{- end }}
{{- end -}}
