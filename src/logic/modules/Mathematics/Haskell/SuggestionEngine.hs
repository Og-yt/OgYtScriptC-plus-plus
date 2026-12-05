{-# LANGUAGE ForeignFunctionInterface #-}
{-# LANGUAGE Safe #-}

module SuggestionEngine where

import Data.List (isPrefixOf, isSuffixOf, isInfixOf)
import Data.Char (toLower)
import qualified Data.Map as M

-- | Suggestion record containing suggestion details
data Suggestion = Suggestion
    { suggestionText :: String        -- ^ The suggested text
    , suggestionType :: SuggestionType -- ^ Type of suggestion
    , suggestionDesc :: String         -- ^ Description for the user
    , suggestionPriority :: Int        -- ^ Priority (higher = more relevant)
    } deriving (Eq, Show)

-- | Type of suggestion
data SuggestionType
    = FunctionSuggestion
    | OperationSuggestion
    | TypeSuggestion
    | ParameterSuggestion
    deriving (Eq, Show, Ord)

-- | Built-in function and operation suggestions
builtInSuggestions :: M.Map String [Suggestion]
builtInSuggestions = M.fromList
    -- Arithmetic operations
    [ ("add", 
        [ Suggestion "haskell_add_pure" FunctionSuggestion "Add two numbers (pure, fast version)" 100
        , Suggestion "haskell_add" FunctionSuggestion "Add two numbers (IO version)" 80
        , Suggestion "addition" OperationSuggestion "Addition operation: a + b" 90
        ])
    
    , ("sub",
        [ Suggestion "haskell_subtract_pure" FunctionSuggestion "Subtract two numbers (pure, fast)" 100
        , Suggestion "haskell_subtract" FunctionSuggestion "Subtract two numbers (IO version)" 80
        , Suggestion "subtraction" OperationSuggestion "Subtraction operation: a - b" 90
        ])
    
    , ("mul",
        [ Suggestion "haskell_multiply_pure" FunctionSuggestion "Multiply two numbers (pure, fast)" 100
        , Suggestion "haskell_multiply" FunctionSuggestion "Multiply two numbers (IO version)" 80
        , Suggestion "multiplication" OperationSuggestion "Multiplication operation: a * b" 90
        ])
    
    , ("div",
        [ Suggestion "haskell_divide_pure" FunctionSuggestion "Divide two numbers (pure, fast)" 100
        , Suggestion "haskell_divide" FunctionSuggestion "Divide two numbers (IO version)" 80
        , Suggestion "division" OperationSuggestion "Division operation: a / b" 90
        ])
    
    -- Type suggestions
    , ("float",
        [ Suggestion "CFloat" TypeSuggestion "C-compatible float type (32-bit)" 100
        , Suggestion "Float" TypeSuggestion "Haskell Float type" 90
        ])
    
    -- Parameter suggestions
    , ("param",
        [ Suggestion "a :: CFloat" ParameterSuggestion "First parameter" 100
        , Suggestion "b :: CFloat" ParameterSuggestion "Second parameter" 90
        ])
    ]

-- | Get suggestions based on user input prefix
getSuggestions :: String -> [Suggestion]
getSuggestions prefix 
    | null prefix = []
    | otherwise = 
        let lowerPrefix = map toLower prefix
            matching = M.filterWithKey (\k _ -> lowerPrefix `isPrefixOf` k) builtInSuggestions
        in concatMap snd (M.toList matching)

-- | Get suggestions based on input with priority ranking
getSuggestionsWithRanking :: String -> [Suggestion]
getSuggestionsWithRanking input =
    let suggestions = getSuggestions input
        ranked = sortByPriority suggestions
    in take 10 ranked  -- Limit to 10 suggestions

-- | Sort suggestions by priority (descending)
sortByPriority :: [Suggestion] -> [Suggestion]
sortByPriority = foldr insertByPriority []
  where
    insertByPriority s [] = [s]
    insertByPriority s (x:xs)
        | suggestionPriority s >= suggestionPriority x = s : x : xs
        | otherwise = x : insertByPriority s xs

-- | Get all available function suggestions
getAllFunctionSuggestions :: [Suggestion]
getAllFunctionSuggestions =
    filter (\s -> suggestionType s == FunctionSuggestion) $
    concatMap snd (M.toList builtInSuggestions)

-- | Get all available operation suggestions
getAllOperationSuggestions :: [Suggestion]
getAllOperationSuggestions =
    filter (\s -> suggestionType s == OperationSuggestion) $
    concatMap snd (M.toList builtInSuggestions)

-- | Get all available type suggestions
getAllTypeSuggestions :: [Suggestion]
getAllTypeSuggestions =
    filter (\s -> suggestionType s == TypeSuggestion) $
    concatMap snd (M.toList builtInSuggestions)

-- | Filter suggestions by type
filterByType :: SuggestionType -> [Suggestion] -> [Suggestion]
filterByType t = filter (\s -> suggestionType s == t)

-- | Fuzzy match suggestions (match if all characters are present in order)
fuzzyMatchSuggestions :: String -> [Suggestion]
fuzzyMatchSuggestions query =
    let allSuggestions = concatMap snd (M.toList builtInSuggestions)
        lowerQuery = map toLower query
        fuzzyMatch str = fuzzyMatchString lowerQuery (map toLower str)
    in filter (\s -> fuzzyMatch (suggestionText s)) allSuggestions

-- | Helper function for fuzzy matching
fuzzyMatchString :: String -> String -> Bool
fuzzyMatchString [] _ = True
fuzzyMatchString _ [] = False
fuzzyMatchString (c:cs) (s:ss)
    | c == s = fuzzyMatchString cs ss
    | otherwise = fuzzyMatchString (c:cs) ss

-- | Get suggestion by exact name
getSuggestionByName :: String -> Maybe Suggestion
getSuggestionByName name =
    let allSuggestions = concatMap snd (M.toList builtInSuggestions)
    in foldr (\s acc -> case acc of
        Just _ -> acc
        Nothing -> if suggestionText s == name then Just s else Nothing) Nothing allSuggestions

-- | Display suggestion in a user-friendly format
formatSuggestion :: Suggestion -> String
formatSuggestion s = 
    unwords [ suggestionText s
            , "(" ++ show (suggestionType s) ++ ")"
            , "- " ++ suggestionDesc s
            , "[priority: " ++ show (suggestionPriority s) ++ "]"
            ]

-- | Display multiple suggestions
displaySuggestions :: [Suggestion] -> String
displaySuggestions suggs =
    if null suggs
    then "No suggestions found"
    else unlines $ map (("  → " ++) . formatSuggestion) suggs

-- | Interactive suggestion helper
-- This function helps users find the right function or operation
suggestInteractive :: String -> IO ()
suggestInteractive input = do
    putStrLn $ "Suggestions for '" ++ input ++ "':"
    putStrLn $ displaySuggestions (getSuggestionsWithRanking input)
    putStrLn ""
    putStrLn "Top suggestions:"
    mapM_ putStrLn $ map (("  • " ++) . suggestionText) $ 
        take 5 (getSuggestionsWithRanking input)

-- | List all available suggestions grouped by type
listAllSuggestions :: IO ()
listAllSuggestions = do
    putStrLn "=== All Available Suggestions ==="
    putStrLn ""
    
    putStrLn "Functions:"
    mapM_ putStrLn $ map (("  • " ++) . suggestionText) getAllFunctionSuggestions
    putStrLn ""
    
    putStrLn "Operations:"
    mapM_ putStrLn $ map (("  • " ++) . suggestionText) getAllOperationSuggestions
    putStrLn ""
    
    putStrLn "Types:"
    mapM_ putStrLn $ map (("  • " ++) . suggestionText) getAllTypeSuggestions
