// Copyright (c) 2026 Douglas Mendes Carmona All Rights Reserved.

#include "Generator/FPCharacterGeneratorFileSystem.h"

bool UFPCharacterGeneratorFileSystem::SaveFile(const FString& FullFileName, const FString& FileContent)
{
	const FString Directory = FPaths::GetPath(FullFileName);

	IPlatformFile& PlatformFile =
		FPlatformFileManager::Get().GetPlatformFile();

	if (!PlatformFile.CreateDirectoryTree(*Directory))
	{
		return false;
	}

	return FFileHelper::SaveStringToFile(FileContent, *FullFileName);
}

void UFPCharacterGeneratorFileSystem::AddEnhancedInputModule()
{
	const FString ProjectName = FApp::GetProjectName();

	const FString BuildCsPath = FPaths::Combine(
		FPaths::ProjectDir(),
		TEXT("Source"),
		ProjectName,
		ProjectName + TEXT(".Build.cs")
	);

	FString Content;
	if (FFileHelper::LoadFileToString(Content, *BuildCsPath))
	{
		if (!Content.Contains("EnhancedInput"))
		{
			const FString PrivateDependenciesString = "PrivateDependencyModuleNames.AddRange(new string[] {";
			const int32 PrivateDependenciesStringStart = Content.Find(PrivateDependenciesString);
			const int32 PrivateDependenciesStringEnd = Content.Find("}", ESearchCase::IgnoreCase, ESearchDir::FromStart, PrivateDependenciesStringStart);
			Content.InsertAt(PrivateDependenciesStringEnd, "\"EnhancedInput\"");
			FFileHelper::SaveStringToFile(Content, *BuildCsPath);
		}
	}	
}
