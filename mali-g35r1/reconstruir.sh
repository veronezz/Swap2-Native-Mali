#!/usr/bin/env bash
set -eu -o pipefail
cd "$(dirname "$0")"
export PATH="$HOME/swap2-mali/java-tools:$PATH"
mkdir -p jars
obter_jar(){
  local url="https://repo.maven.apache.org/maven2/$1.jar" file="jars/${1##*/}.jar" hash
  hash=$(curl -fsSL --retry 2 "$url.sha1" | cut -c1-40)
  [[ "$hash" =~ ^[a-fA-F0-9]{40}$ ]]
  if [[ ! -s "$file" ]]; then curl -fsSL --retry 2 "$url" -o "$file.part"; mv "$file.part" "$file"; fi
  echo "$hash  $file" | sha1sum -c -
}
obter_jar org/smali/dexlib2/2.5.2/dexlib2-2.5.2
obter_jar com/google/guava/guava/27.1-android/guava-27.1-android
obter_jar com/google/guava/failureaccess/1.0.1/failureaccess-1.0.1
obter_jar com/google/code/findbugs/jsr305/3.0.2/jsr305-3.0.2
javac -proc:none -cp 'jars/*' Fork35.java
java -cp '.:jars/*' Fork35 main.dex new.dex
python delta.py
