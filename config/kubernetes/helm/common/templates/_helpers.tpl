{{/*
TODO .Capabilities.APIVersions contain resource types,I can check are there onetick.com/memloader if yes then controller installed and I can use it,else I need to setup portable memloader
*/}}

{{/*
Expand the name of the chart.
*/}}
{{- define "omd.name" -}}
{{- default .Chart.Name (include "omd.tpl-without-globals" (dict "val" .Values.nameOverride "vars" $)) | trunc 63 | trimSuffix "-" }}
{{- end }}

{{/*
Create a default fully qualified app name.
We truncate at 63 chars because some Kubernetes name fields are limited to this (by the DNS naming spec).
If release name contains chart name it will be used as a full name.
*/}}
{{- define "omd.fullname" -}}
{{- if .Values.fullnameOverride }}
{{- include "omd.tpl-without-globals" (dict "val" .Values.fullnameOverride "vars" $) | trunc 63 | trimSuffix "-" }}
{{- else }}
{{- $name := default .Chart.Name (include "omd.tpl-without-globals" (dict "val" .Values.nameOverride "vars" $)) }}
{{- if contains $name .Release.Name }}
{{- .Release.Name | trunc 63 | trimSuffix "-" }}
{{- else }}
{{- printf "%s-%s" .Release.Name $name | trunc 63 | trimSuffix "-" }}
{{- end }}
{{- end }}
{{- end }}

{{/*
Create chart name and version as used by the chart label.
*/}}
{{- define "omd.chart" -}}
{{- printf "%s-%s" .Chart.Name .Chart.Version | replace "+" "_" | trunc 63 | trimSuffix "-" }}
{{- end }}

{{/*
Common labels
*/}}
{{- define "omd.labels" -}}
helm.sh/chart: {{ include "omd.chart" . }}
{{ include "omd.selectorLabels" (dict "suffix" "" "vars" .) }}
{{- if .Chart.AppVersion }}
app.kubernetes.io/version: {{ .Chart.AppVersion | quote }}
{{- end }}
app.kubernetes.io/managed-by: {{ .Release.Service }}
{{- with .Values.commonLabels }}
{{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- end }}

{{/*
Common annotations
*/}}
{{- define "omd.annotations" -}}
{{- with .Values.commonAnnotations }}
{{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- end }}

{{/*
Common parameters
*/}}
{{- define "omd.commonParameters" -}}
metadata:
  labels: {{ ( include "omd.labels" . ) | nindent 4 }} 
  annotations: {{ (include "omd.annotations" . ) | nindent 4 }}
{{- end }}


{{/*
Selector labels
*/}}
{{- define "omd.selectorLabels" -}}
app.kubernetes.io/name: {{ include "omd.name" .vars }}{{ .suffix }}
app.kubernetes.io/instance: {{ .vars.Release.Name }}
{{- end }}

{{- define "omd.ftLabels" -}}
{{- if .omdFtSuffix }}
onetick.com/ft-name: {{ .omdFtSuffix }}
{{- end }}
{{- end }}

{{/*
Create the name of the service account to use
*/}}
{{- define "omd.serviceAccountName" -}}
{{- include "omd.tpl" (dict "val" ( .Values.serviceAccount.name | default (include "omd.fullname" .)) "vars" $)}}
{{- end }}

{{/*
Create the name of the service to use
*/}}
{{- define "omd.serviceName" -}}
{{- include "omd.tpl" (dict "val" ( .Values.service.name | default (include "omd.fullname" .)) "vars" $)}}
{{- end }}

{{- define "omd.containerPort" -}}
{{ include "omd.tpl" (dict "val" (or .Values.containerPort 40001) "vars" $) }} 
{{- end }}


{{- define "omd.tickServicePort" -}}
{{ ( include "omd.tpl" (dict "val" .Values.service.port  "vars" $) ) }}
{{- end }}

{{/*
Create the name of the service account to use
*/}}
{{- define "omd.serviceType" -}}
{{- include "omd.tpl" (dict "val" .Values.service.type "vars" $) }}
{{- end }}

{{- define "omd.hpaApiVersion" -}}
{{- if semverCompare "<1.23-0" .Capabilities.KubeVersion.Version -}}
{{- print "autoscaling/v2beta2" -}}
{{- else -}}
{{- print "autoscaling/v2" -}}
{{- end -}}
{{- end -}}

{{/*
Create the name of the role binding to use
*/}}
{{- define "omd.roleBindingName" -}}
{{- default (include "omd.tpl" (dict "val" (.Values.roleBinding).name "vars" $)) (include "omd.fullname" .) }}
{{- end }}

{{/*
Create the name of the role binding to use
*/}}
{{- define "omd.roleName" -}}
{{- default (include "omd.tpl" (dict "val" (.Values.role).name "vars" $)) (include "omd.fullname" .) }}
{{- end }}

{{- define "omd.isEnvVarDefined" -}}
{{ range .array }}
{{- if eq .name $.value -}}{{"a"}}{{- end -}}
{{ end }}
{{- end }}



{{- define "omd.global_vars" -}}
omd:
  fullname: {{(include "omd.fullname" .)}}
  name: {{(include "omd.name" .)}}
{{- end -}}

{{- define "omd.tpl" -}}
  {{- if typeIs "string" .val }}
    {{- tpl .val (merge .vars ( (include "omd.global_vars" .vars) | fromYaml)) }}
  {{- else }}
    {{- tpl (.val | toYaml) (merge .vars ((include "omd.global_vars" .vars) | fromYaml)) }}
  {{- end }}
{{- end -}}

{{- define "omd.tpl-without-globals" -}}
  {{- if typeIs "string" .val }}
    {{- tpl .val .vars }}
  {{- else }}
    {{- tpl (.val | toYaml) .vars }}
  {{- end }}
{{- end -}}


{{- define "omd.podParams"}}
{{- with .Values.image.pullSecrets }}
imagePullSecrets:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2   }}
{{- end }}
{{- with .Values.automountServiceAccountToken }}
automountServiceAccountToken: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.shareProcessNamespace }}
shareProcessNamespace: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.hostAliases }} 
hostAliases:
  {{- include "omd.tpl" (dict "val" . "vars" $)  | nindent 2  }}
{{- end }}
{{- with .Values.hostNetwork }}
hostNetwork: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.hostIPC }}
hostIPC: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.priorityClassName }}
priorityClassName: {{ include "omd.tpl" (dict "val" . "vars" $) | quote }}
{{- end }}
{{- with .Values.schedulerName }}
schedulerName: {{ include "omd.tpl" (dict "val" . "vars" $) | quote }}
{{- end }}
{{- with .Values.podSecurityContext }}
securityContext:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2   }}
{{- end }} 
{{- with .Values.topologySpreadConstraints }}
topologySpreadConstraints:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2   }}
{{- end }}
{{- with .Values.terminationGracePeriodSeconds }}
terminationGracePeriodSeconds: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.initContainers }}
initContainers:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2   }}
{{- end }} 
{{- with .Values.restartPolicy }}
restartPolicy: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.nodeSelector }}
nodeSelector:
  {{- include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
{{- with .Values.affinity }} 
affinity:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2 }}
{{- end }}
{{- with .Values.tolerations }} 
tolerations:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2 }}
{{- end }}
{{- end -}}

{{- define "omd.containerParams" }}
{{- with .Values.containerSecurityContext }}
securityContext:
  {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 2  }}
{{- end }}
image: "{{ if .Values.image.registry}}{{(include "omd.tpl" (dict "val" .Values.image.registry "vars" $))}}{{else}}{{"939286301355.dkr.ecr.us-east-1.amazonaws.com" }}{{end}}/{{ if .Values.image.repository}}{{(include "omd.tpl" (dict "val" .Values.image.repository "vars" $))}}{{else}}{{"onetick-server" }}{{end}}:{{ if .Values.image.release}}{{(include "omd.tpl" (dict "val" .Values.image.release "vars" $))}}{{else}}{{"latest_stable" }}{{end}}"
{{- with .Values.image.pullPolicy }}
imagePullPolicy: {{ include "omd.tpl" (dict "val" . "vars" $) }}
{{- end }}
env:
  {{- with .Values.licenseServers }}
  - name: OMD_KUBE_LICENSE_SERVER
    value: {{ include "omd.tpl" (dict "val" . "vars" $) | quote }}
  {{- end}}
  {{- if not ( include "omd.isEnvVarDefined" (dict "array" .Values.env "value" "USE_GRANT_LICENSE_MODE" ) ) }}
  - name: USE_GRANT_LICENSE_MODE
    value: "1"
  {{- end }}
  {{- range .Values.volumeMounts }} 
  - name: OMD_KUBE_VOLUME_{{ include "omd.tpl" (dict "val" .name "vars" $) | replace "-" "_" | upper }} 
    value: {{ include "omd.tpl" (dict "val" .mountPath "vars" $) | quote }} 
  {{- end}}
  {{- with .Values.env }}
  {{- include "omd.tpl" (dict "val" . "vars" $) |  nindent 2 }} 
  {{- end}}
  {{- with $.omdAdditionalEnvs }}
    {{- include . $ | nindent 2 }}
  {{- end }} 

  {{- if .Values.licenseFile }}
  - name: OMD_KUBE_LICENSE_DIR
    value: /var/run/onetick.com/license_repository_dir
  {{- end }}
envFrom:
{{- with .Values.envFrom }} 
  {{- include "omd.tpl" (dict "val" . "vars" $) |  nindent 2 }}
{{- end }}
{{- with .Values.resources }}
resources:
  {{- include "omd.tpl" (dict "val" . "vars" $) |  nindent 2 }}
{{- end }}
{{- end -}}

{{- define "omd.namespace" }}
{{- if .Values.namespaceOverride }}
{{- include "omd.tpl" (dict "val" .Values.namespaceOverride "vars" $)  }}
{{- else }}
{{- .Release.Namespace | quote }}
{{- end }}
{{- end}}

{{- define "copyForFtResources" -}}

{{ $c := 0 | int }}
{{- range $.globals.Values.ft -}} 
{{ if or ( eq $.keyToBeFiltered "" ) ( hasKey . $.keyToBeFiltered ) }}
{{- include $.templateName (merge ( dict "Values" ( omit . "name") "omdFtSuffix" (printf "-%s" .name) "omdFtName" .name )  $.globals)  -}}
{{ $c = add1 $c  }}

{{- end -}}
{{- end -}}

{{ if eq $c 0 }}
{{- include $.templateName (merge ( dict "Values" ( omit . "name") "omdFtSuffix" "" "omdFtName" "")  $.globals)  -}}

{{- else -}}

{{ if ne $c (len $.globals.Values.ft ) }}
{{- include $.templateName (merge ( dict "Values" ( omit . "name") "omdFtSuffix" "-common" "omdFtName" "common")  $.globals)  -}}

{{- end -}}

{{- end -}}
{{- end -}}

{{- define "omd.generateStatefulSetName" -}}{{- include "omd.namespace" . | replace "\"" "" -}}/{{- include "omd.fullname" . -}}{{- .omdFtSuffix -}},{{- end -}}


{{- define "getFtSuffixName" -}}

{{- $c := 0 | int -}}
{{- $found := 0 | int -}}
{{- range .globals.Values.ft -}} 
{{- if or ( eq $.key "" ) ( hasKey . $.key ) -}}

{{- if eq .name $.globals.omdFtName -}}
{{- (printf "-%s" .name) -}}
{{- $found = add1 $found -}}
{{- end -}}

{{- $c = add1 $c  -}}
{{- end -}}
{{- end -}}

{{- if eq $c 0  -}}
{{- "" -}}
{{- else -}}
{{- if and (ne $c (len $.globals.Values.ft ) ) (eq $found 0) -}}
{{- "-common" -}}
{{- end -}}
{{- end -}}

{{- end -}}



{{- define "omd.memloaderStatefulSetContainerTemplate" }} #TODO change and use as general template for all containers of all helm packages
- name: {{ .omdContainerName }}
  {{- include "omd.containerParams" $ | nindent 2}}
  {{- if (.Values.diagnosticMode).enabled }}
  {{- with .Values.diagnosticMode.command }}
  command:
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }}
  {{- with .Values.diagnosticMode.args }}
  args:
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }}
  {{- else }}
  {{- with .Values.command }}
  command:
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }}
  {{- with .Values.args }}
  args:
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }}
  {{- end }}
  volumeMounts: 
  {{- with .Values.volumeMounts }}
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }} 
  {{- with $.omdAdditionalVolumeMounts }}
    {{- include . $ | nindent 4 }}
  {{- end }} 
  {{- with .Values.lifecycleHooks }}
  lifecycle:
    {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
  {{- end }}
  #TODO add           
  # lifecycle:
  #   preStop:
  #     exec:
  #       command: ["/bin/sh","-c","tickdb_query.exe -otq_file deregister_pod.otq"]

  ports:
    {{- with .Values.containerPort }}
    - name: {{ $.omdContainerName }}
      containerPort: {{ include "omd.containerPort" $}}
      protocol: TCP
    {{- end }}
    {{- with .Values.extraContainerPorts }} 
      {{- include "omd.tpl" (dict "val" . "vars" $) | nindent 4 }}
    {{- end }}
  #startupProbe: TODO
  # livenessProbe:
  #   httpGet:
  #     path: /
  #     port: http
  # readinessProbe:
  #   httpGet:
  #     path: /
  #     port: http
{{- end}}

{{- define "omd.variableMerger" }}
{{ include .func (merge (dict "Values" ((.key | default dict) | deepCopy)  ) .globals ( omit . "key" "globals" )  ) }} #we need deep copy to avoid from infinite recursion
{{- end }}
